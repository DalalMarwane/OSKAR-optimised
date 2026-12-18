/*
 * Copyright (c) 2011-2026, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

/* NOTE: this version supports CPU-resident workers in a CUDA-enabled build.
 * A CUDA-disabled OSKAR build also needs the CUDA include/API and stream
 * calls guarded with the CUDA feature macro used by that build system.
 */
#include <cuda_runtime_api.h>
#include <time.h>
#include <stdio.h>
#include "interferometer/private_interferometer.h"
#include "interferometer/oskar_interferometer.h"
#include "convert/oskar_convert_apparent_ra_dec_to_enu_directions.h"
#include "convert/oskar_convert_ecef_to_station_uvw.h"
#include "convert/oskar_convert_mjd_to_gast_fast.h"
#include "correlate/oskar_auto_correlate.h"
#include "correlate/oskar_cross_correlate.h"
#include "interferometer/oskar_evaluate_jones_E.h"
#include "interferometer/oskar_evaluate_jones_K.h"
#include "interferometer/oskar_evaluate_jones_R.h"
#include "utility/oskar_device.h"
#include "utility/oskar_cuda_stream.h"

#include <string.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef OSKAR_ENABLE_MPI_TRANSFER
#include "mem/oskar_mem_element_size.h"
#include "vis/oskar_vis_block_accessors.h"
#include <mpi.h>
#include <stdio.h>
#include <stdint.h>
#include <limits.h>

static void send_visibilities(
        const oskar_VisBlock* vis_block,
        int device_id,
        int block_index,
        int* status)
{
    const oskar_Mem* xcorr =
            oskar_vis_block_cross_correlations_const(vis_block);

    if (!xcorr) {
        fprintf(stderr, "[MPI SEND] NULL xcorr, block=%d\n",
                block_index);
        *status = 1;
        return;
    }

    const void* source_ptr = oskar_mem_void_const(xcorr);
    const size_t num_elements = oskar_mem_length(xcorr);
    const size_t element_size =
            oskar_mem_element_size(oskar_mem_type(xcorr));
    const size_t bytes = num_elements * element_size;
    const int location = oskar_mem_location(xcorr);

    fprintf(stderr,
            "[MPI SEND] block=%d device=%d location=%d "
            "ptr=%p elements=%zu element_size=%zu bytes=%zu\n",
            block_index, device_id, location, source_ptr,
            num_elements, element_size, bytes);
    fflush(stderr);

    if (!source_ptr && bytes > 0) {
        fprintf(stderr, "[MPI SEND] NULL source pointer\n");
        *status = 1;
        return;
    }

    if (location != OSKAR_CPU && location != OSKAR_GPU) {
        fprintf(stderr, "[MPI SEND] Unsupported location=%d\n",
                location);
        *status = 1;
        return;
    }

    if (bytes > INT_MAX) {
        fprintf(stderr, "[MPI SEND] Payload exceeds INT_MAX: %zu\n",
                bytes);
        *status = 1;
        return;
    }

    fprintf(stderr, "[MPI SEND] Entering MPI_Send\n");
    fflush(stderr);

    int provided = -1;
    int is_main = -1;
    int mpi_initialized = 0;
    MPI_Initialized(&mpi_initialized);

    fprintf(stderr, "[MPI DEBUG] initialized=%d\n", mpi_initialized);
    fflush(stderr);

    if (!mpi_initialized) {
      fprintf(stderr, "[MPI DEBUG] MPI is not initialized!\n");
      *status = 1;
      return;
    }

    MPI_Query_thread(&provided);
    MPI_Is_thread_main(&is_main);

    fprintf(stderr,
        "[MPI THREAD] provided=%d is_main=%d\n",
        provided, is_main);
    fflush(stderr);

    const int tag = (device_id >= 0) ? device_id : 0;

    const int rc = MPI_Send(
            (void*)source_ptr,
            (int)bytes,
            MPI_BYTE,
            1,
            tag,
            MPI_COMM_WORLD);

    fprintf(stderr, "[MPI SEND] MPI_Send returned %d\n", rc);
    fflush(stderr);

    if (rc != MPI_SUCCESS) {
        fprintf(stderr,
                "[MPI SEND] Failed: block=%d device=%d rc=%d\n",
                block_index, device_id, rc);
        *status = 1;
    }
}
#endif


static void sim_baselines(oskar_Interferometer* h, DeviceData* d,
        ChannelStreamData* s, const oskar_Sky* sky_in,
        int channel_index_block, int time_index_block,
        int channel_index_sim, int time_index_sim, int* status);

static unsigned int disp_width(unsigned int v);

void oskar_interferometer_run_block(oskar_Interferometer* h, int block_index,
        int device_id, int* status)
{
    int chan_index_start = 0, chan_index_end = 0;
    int time_index_start = 0, time_index_end = 0;
    DeviceData* d = 0;
    if (*status) { return; }

    /* Check that initialisation has happened. We can't initialise here,
     * as we're already multi-threaded at this point. */
    if (!h->header)
    {
        *status = OSKAR_ERR_MEMORY_NOT_ALLOCATED;
        oskar_log_error(h->log, "Simulator not initalised. "
                "Call oskar_interferometer_check_init() first.");
        return;
    }

    /* Set the GPU to use. */
    if (device_id >= 0 && device_id < h->num_gpus)
       {
        oskar_device_set(h->dev_loc, h->gpu_ids[device_id], status);
       }

    /* Get per-device data. */
    d = &(h->d[device_id]);

    const int use_gpu = (oskar_mem_location(
            oskar_vis_block_cross_correlations(d->vis_block)) == OSKAR_GPU);

    if (use_gpu)
    {
        if (!d->stream_main)
            d->stream_main = oskar_cuda_stream_create(status);

        for (int sid = 0; sid < OSKAR_NUM_CHANNEL_STREAMS; ++sid)
        {
            ChannelStreamData* s = &d->chan_stream[sid];
            if (!s->stream)
                s->stream = oskar_cuda_stream_create(status);
        }

        oskar_cuda_stream_set_current(d->stream_main);
    }
    oskar_timer_resume(d->tmr_compute);
    oskar_vis_block_clear(d->vis_block, status);

    /* Set the visibility block meta-data. */
    const int total_chunks = h->num_sky_chunks;
    const int total_chans = h->num_channels;
    const int total_times = h->num_time_steps;
    const int num_blocks_chan = (total_chans + h->max_channels_per_block - 1) / h->max_channels_per_block;
    const int i_block_chan = block_index % num_blocks_chan;
    const int i_block_time = block_index / num_blocks_chan;
    const double obs_start_mjd = h->time_start_mjd_utc;
    const double dt_dump_days = h->time_inc_sec / 86400.0;
    chan_index_start = i_block_chan * h->max_channels_per_block;
    chan_index_end = chan_index_start + h->max_channels_per_block - 1;
    time_index_start = i_block_time * h->max_times_per_block;
    time_index_end = time_index_start + h->max_times_per_block - 1;
    if (time_index_end >= total_times)
    {
        time_index_end = total_times - 1;
    }
    if (chan_index_end >= total_chans)
    {
        chan_index_end = total_chans - 1;
    }
    const int num_times_block = 1 + time_index_end - time_index_start;
    const int num_chans_block = 1 + chan_index_end - chan_index_start;

    /* Set the size of the block. */
    oskar_vis_block_resize(d->vis_block, num_times_block, num_chans_block, oskar_vis_block_num_stations(d->vis_block), status);
    oskar_vis_block_set_start_time_index(d->vis_block, time_index_start);
    oskar_vis_block_set_start_channel_index(d->vis_block, chan_index_start);

    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    size_t free_bytes_after = 0, total_bytes = 0;
    (void)free_bytes_after;
    (void)total_bytes;

    while (!h->coords_only)
    {
        oskar_Sky* sky = 0;
        int i_channel = 0;

        oskar_mutex_lock(h->mutex);
        const int i_work_unit = (h->work_unit_index)++;
        oskar_mutex_unlock(h->mutex);
        if ((i_work_unit >= num_times_block * total_chunks) || *status) { break; }

        /* Convert slice index to chunk/time index. */
        const int i_chunk    = i_work_unit / num_times_block;
        const int i_time     = i_work_unit - i_chunk * num_times_block;
        const int sim_time_idx = time_index_start + i_time;

        /* Copy sky chunk to device only if different from the previous one. */
        if (i_chunk != d->previous_chunk_index)
        {
            oskar_timer_resume(d->tmr_copy);
            oskar_sky_copy(d->chunk, h->sky_chunks[i_chunk], status);
            oskar_timer_pause(d->tmr_copy);
        }
        sky = h->apply_horizon_clip ? d->chunk_clip : d->chunk;

        /* Apply horizon clip if required. */
        if (h->apply_horizon_clip)
        {
            double gast = 0.0, mjd = 0.0;
            mjd = obs_start_mjd + dt_dump_days * (sim_time_idx + 0.5);
            gast = oskar_convert_mjd_to_gast_fast(mjd);
            oskar_timer_resume(d->tmr_clip);
            oskar_sky_horizon_clip(d->chunk_clip, d->chunk, d->tel, gast, d->station_work, status);
            oskar_timer_pause(d->tmr_clip);
        }

        if (use_gpu)
            oskar_cuda_stream_synchronize(d->stream_main, status);

        /* Simulate all baselines for all channels for this time and chunk. */
        for (i_channel = 0; i_channel < num_chans_block; i_channel += OSKAR_NUM_CHANNEL_STREAMS)
        {
            int sid = 0;
            for (sid = 0; sid < OSKAR_NUM_CHANNEL_STREAMS; ++sid)
               {
                const int ch = i_channel + sid;
                if (ch >= num_chans_block || *status) break;
                const int sim_chan_idx = chan_index_start + ch;
                ChannelStreamData* s = &d->chan_stream[sid];
                if (use_gpu)
                    oskar_cuda_stream_set_current(s->stream);
                oskar_mutex_lock(h->mutex);
                oskar_mutex_unlock(h->mutex);
                sim_baselines(h, d, s, sky, ch, i_time, sim_chan_idx, sim_time_idx, status);
               }

            if (use_gpu)
            {
                for (int sid = 0; sid < OSKAR_NUM_CHANNEL_STREAMS; ++sid)
                {
                    ChannelStreamData* s = &d->chan_stream[sid];
                    oskar_cuda_stream_synchronize(s->stream, status);
                }
                oskar_cuda_stream_set_current(d->stream_main);
            }
        }

        d->previous_chunk_index = i_chunk;
    }

    clock_gettime(CLOCK_MONOTONIC, &end);

    /* Copy the visibility block to host memory. */
    const int i_active = block_index % 2;
    oskar_timer_resume(d->tmr_copy);

    struct timespec start_cpy, end_cpy;
    clock_gettime(CLOCK_MONOTONIC, &start_cpy);
    oskar_vis_block_copy(d->vis_block_cpu[i_active], d->vis_block, status);
    clock_gettime(CLOCK_MONOTONIC, &end_cpy);

    if (use_gpu)
    {
        cudaMemGetInfo(&free_bytes_after, &total_bytes);
    }

    #ifdef OSKAR_ENABLE_MPI_TRANSFER
    if (!*status &&
      getenv("OSKAR_MPI_TRANSFER") &&
      strcmp(getenv("OSKAR_MPI_TRANSFER"), "1") == 0)
    {
        send_visibilities(d->vis_block, device_id, block_index, status);
    }
    #endif
    if (use_gpu)
       oskar_cuda_stream_synchronize(d->stream_main, status);

    oskar_timer_pause(d->tmr_copy);
    oskar_timer_pause(d->tmr_compute);
}


static void sim_baselines(oskar_Interferometer* h, DeviceData* d,
        ChannelStreamData* s, const oskar_Sky* sky_in,
        int channel_index_block, int time_index_block,
        int channel_index_sim, int time_index_sim, int* status)
{
    const int num_baselines   = oskar_telescope_num_baselines(d->tel);
    const int num_stations    = oskar_telescope_num_stations(d->tel);
    const int num_src         = oskar_sky_int(sky_in, OSKAR_SKY_NUM_SOURCES);
    const int num_times_block = oskar_vis_block_num_times(d->vis_block);
    const int num_chans_block = oskar_vis_block_num_channels(d->vis_block);

    if (num_src == 0 ||
            time_index_block >= num_times_block ||
            channel_index_block >= num_chans_block)
    {
        return;
    }

    const double dt_dump_days = h->time_inc_sec / 86400.0;
    const double t_start = h->time_start_mjd_utc;
    const double t_dump = t_start + dt_dump_days * (time_index_sim + 0.5);
    const double gast_rad = oskar_convert_mjd_to_gast_fast(t_dump);
    const double freq = h->freq_start_hz + channel_index_sim * h->freq_inc_hz;

    oskar_sky_copy(s->sky, sky_in, status);
    oskar_sky_scale_flux_with_frequency(s->sky, freq, status);

    const oskar_Mem* const src_flux[] = {
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_I_JY, 0),
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_Q_JY, 0),
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_U_JY, 0),
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_V_JY, 0)
    };

    oskar_telescope_uvw(
            d->tel,
            h->casa_phase_convention,
            1,
            0,
            1,
            t_start, dt_dump_days, time_index_sim,
            s->uvw[0], s->uvw[1], s->uvw[2], 0, 0, 0, status
    );

    const oskar_Mem* const uvw[] = {
            s->uvw[0], s->uvw[1], s->uvw[2]
    };

    const oskar_Mem* lmn[3];

    if (oskar_telescope_phase_centre_coord_type(d->tel) == OSKAR_COORDS_AZEL)
    {
        const double lst_rad = gast_rad + oskar_telescope_lon_rad(d->tel);

        oskar_convert_apparent_ra_dec_to_enu_directions(
                num_src,
                oskar_sky_column_const(s->sky, OSKAR_SKY_RA_RAD, 0),
                oskar_sky_column_const(s->sky, OSKAR_SKY_DEC_RAD, 0),
                lst_rad, oskar_telescope_lat_rad(d->tel),
                0, s->lmn[0], s->lmn[1], s->lmn[2], status
        );

        lmn[0] = s->lmn[0];
        lmn[1] = s->lmn[1];
        lmn[2] = s->lmn[2];
    }
    else
    {
        lmn[0] = oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_L, 0);
        lmn[1] = oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_M, 0);
        lmn[2] = oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_N, 0);
    }

    if (s->R)
    {
        oskar_jones_set_size(s->R, num_stations, num_src, status);
    }
    oskar_jones_set_size(s->J, num_stations, num_src, status);
    oskar_jones_set_size(s->E, num_stations, num_src, status);
    oskar_jones_set_size(s->K, num_stations, num_src, status);

    const oskar_Mem* const source_coords[] = {
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_L, 0),
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_M, 0),
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_N, 0)
    };

    oskar_timer_resume(d->tmr_E);
    oskar_evaluate_jones_E(
            s->E, OSKAR_COORDS_REL_DIR, num_src, source_coords,
            oskar_sky_double(s->sky, OSKAR_SKY_REF_RA_RAD),
            oskar_sky_double(s->sky, OSKAR_SKY_REF_DEC_RAD),
            d->tel, time_index_sim, t_start, t_dump, freq,
            s->station_work, status
    );
    oskar_timer_pause(d->tmr_E);

    if (s->R)
    {
        oskar_timer_resume(d->tmr_E);
        oskar_evaluate_jones_R(
                s->R, num_src,
                oskar_sky_column_const(s->sky, OSKAR_SKY_RA_RAD, 0),
                oskar_sky_column_const(s->sky, OSKAR_SKY_DEC_RAD, 0),
                d->tel, gast_rad, status
        );
        oskar_timer_pause(d->tmr_E);

        oskar_timer_resume(d->tmr_join);
        oskar_jones_join(s->R, s->E, s->R, status);
        oskar_timer_pause(d->tmr_join);
    }

    oskar_timer_resume(d->tmr_K);
    oskar_evaluate_jones_K(
            s->K, num_src,
            lmn[0], lmn[1], lmn[2],
            uvw[0], uvw[1], uvw[2],
            freq, src_flux[0],
            h->source_min_jy, h->source_max_jy,
            h->ignore_w_components, status
    );
    oskar_timer_pause(d->tmr_K);

    oskar_timer_resume(d->tmr_join);
    oskar_jones_join(s->J, s->K, s->R ? s->R : s->E, status);
    oskar_timer_pause(d->tmr_join);

    if (oskar_gains_defined(oskar_telescope_gains(d->tel)))
    {
        oskar_gains_evaluate(
                oskar_telescope_gains(d->tel),
                time_index_sim, freq, s->gains, 0, status
        );
        oskar_jones_apply_station_gains(s->J, s->gains, status);
    }

    oskar_jones_apply_cable_length_errors(
            s->J,
            freq,
            oskar_telescope_station_cable_length_error_const(d->tel, 0),
            oskar_telescope_station_cable_length_error_const(d->tel, 1),
            status
    );

    const int offset = num_chans_block * time_index_block + channel_index_block;

    oskar_timer_resume(d->tmr_correlate);

    if (oskar_vis_block_has_auto_correlations(d->vis_block))
    {
        oskar_auto_correlate(
                num_src, s->J, src_flux, num_stations * offset,
                oskar_vis_block_auto_correlations(d->vis_block), status
        );
    }

    if (oskar_vis_block_has_cross_correlations(d->vis_block))
    {
        const int source_type = oskar_sky_int(s->sky, OSKAR_SKY_USE_EXTENDED);

        const oskar_Mem* const src_extended[] = {
                oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_EXT_A, 0),
                oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_EXT_B, 0),
                oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_EXT_C, 0)
        };

        oskar_cross_correlate(
                h->casa_phase_convention,
                source_type, num_src, s->J,
                src_flux, lmn, src_extended,
                d->tel, uvw,
                gast_rad, freq, num_baselines * offset,
                oskar_vis_block_cross_correlations(d->vis_block), status
        );
    }
}


static unsigned int disp_width(unsigned int v)
{
    return (v >= 100000u) ? 6 : (v >= 10000u) ? 5 : (v >= 1000u) ? 4 :
            (v >= 100u) ? 3 : (v >= 10u) ? 2u : 1u;
}

#ifdef __cplusplus
}
#endif
