/*
 * Copyright (c) 2011-2026, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

#include <cuda_runtime_api.h>
#include <time.h>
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

#ifdef OSKAR_ENABLE_MPI_TRANSFER
#include <mpi.h>
#include <limits.h>
#include <stdint.h>
#include "mem/oskar_mem_element_size.h"
#include "vis/oskar_vis_block_accessors.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif


#ifdef OSKAR_ENABLE_MPI_TRANSFER

static void send_gpu_visibilities(
        const oskar_VisBlock* vis_block,
        int device_id,
        int block_index,
        int* status)
{
    const oskar_Mem* xcorr = oskar_vis_block_cross_correlations_const(vis_block);
    const void* gpu_ptr = oskar_mem_void_const(xcorr);
    const size_t num_elements = oskar_mem_length(xcorr);
    const size_t element_size =
            oskar_mem_element_size(oskar_mem_type(xcorr));
    const size_t bytes = num_elements * element_size;
    int location = oskar_mem_location(xcorr);

    if (location != OSKAR_GPU)
    {
        fprintf(stderr,
                "MPI visibility transfer: buffer is not GPU-resident "
                "(location=%d).\n", location);
        *status = 1;
        return;
    }

    if (bytes > INT_MAX)
    {
        fprintf(stderr,
                "MPI visibility transfer: buffer exceeds INT_MAX bytes; "
                "chunking is required.\n");
        *status = 1;
        return;
    }

    if (MPI_Send((void*)gpu_ptr, (int)bytes, MPI_BYTE,
            1, device_id, MPI_COMM_WORLD) != MPI_SUCCESS)
    {
        fprintf(stderr,
                "MPI visibility transfer failed: block=%d device=%d.\n",
                block_index, device_id);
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
    if (*status) return;

    /* Check that initialisation has happened. We can't initialise here,
     * as we're already multi-threaded at this point. */
    if (!h->header)
    {
        *status = OSKAR_ERR_MEMORY_NOT_ALLOCATED;
        oskar_log_error(h->log, "Simulator not initalised. "
                "Call oskar_interferometer_check_init() first.");
        return;
    }

    /* Set the GPU to use. (Supposed to be a very low-overhead call.) */
    if (device_id >= 0 && device_id < h->num_gpus)
       {
        oskar_device_set(h->dev_loc, h->gpu_ids[device_id], status);
       }

    /* Get per-device data. */
    d = &(h->d[device_id]);

    /* Create main CUDA stream. */
    if (!d->stream_main)
       {
        d->stream_main = oskar_cuda_stream_create(status);
       }

     /* Create one CUDA stream per channel workspace. */
     for (int sid = 0; sid < OSKAR_NUM_CHANNEL_STREAMS; ++sid)
         {
            //fprintf(stderr, "STATUS is : %d , sid : %d \n", *status, sid);	
	    ChannelStreamData* s = &d->chan_stream[sid];
            if (!s->stream)
                {
                s->stream = oskar_cuda_stream_create(status);
                //fprintf(stderr, "[STREAM CREATE] sid=%d stream=%p status=%d\n", sid, s->stream, *status);
                }
        }

    /*
    * Make this stream the current stream for this worker thread.
    * Lower-level CUDA calls can retrieve it using oskar_cuda_stream_get_current().
    */
    oskar_cuda_stream_set_current(d->stream_main);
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

    printf("==============================================================================================================================\n");
    /* Go though all possible work units in the block. A work unit is defined
     * as the simulation for one time and one sky chunk. */
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    size_t free_bytes = 0, free_bytes_after = 0, total_bytes = 0;
    
    while (!h->coords_only)
    {
        oskar_Sky* sky = 0;
        int i_channel = 0;

        oskar_mutex_lock(h->mutex);
        const int i_work_unit = (h->work_unit_index)++;
        oskar_mutex_unlock(h->mutex);
        if ((i_work_unit >= num_times_block * total_chunks) || *status) break;

        /* Convert slice index to chunk/time index. */
        const int i_chunk      = i_work_unit / num_times_block;
        const int i_time       = i_work_unit - i_chunk * num_times_block;
        const int sim_time_idx = time_index_start + i_time;
       
        /* Copy sky chunk to device only if different from the previous one. */
        if (i_chunk != d->previous_chunk_index)
        {
            //printf("sky copy START \n");
            oskar_timer_resume(d->tmr_copy);
            oskar_sky_copy(d->chunk, h->sky_chunks[i_chunk], status);
            oskar_timer_pause(d->tmr_copy);
	    //printf("sky copy DONE \n");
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

	oskar_cuda_stream_synchronize(d->stream_main, status);

        /* Simulate all baselines for all channels for this time and chunk. */
        const int num_sources = oskar_sky_int(sky, OSKAR_SKY_NUM_SOURCES);
        
	for (i_channel = 0; i_channel < num_chans_block; i_channel += OSKAR_NUM_CHANNEL_STREAMS)
        {
            int sid = 0;
            /* Launch up to OSKAR_NUM_CHANNEL_STREAMS channels concurrently. */
            for (sid = 0; sid < OSKAR_NUM_CHANNEL_STREAMS; ++sid)
               {
                const int ch = i_channel + sid;
                if (ch >= num_chans_block || *status) break;
                const int sim_chan_idx = chan_index_start + ch;
                ChannelStreamData* s = &d->chan_stream[sid];
                oskar_cuda_stream_set_current(s->stream);
                oskar_mutex_lock(h->mutex);
		oskar_mutex_unlock(h->mutex);
                sim_baselines(h, d, s, sky, ch, i_time, sim_chan_idx, sim_time_idx, status);
               }

	    for (int sid = 0; sid < OSKAR_NUM_CHANNEL_STREAMS; ++sid)
	        {
	        ChannelStreamData* s = &d->chan_stream[sid];
                oskar_cuda_stream_synchronize(s->stream, status);
	        }
    	    
	    oskar_cuda_stream_set_current(d->stream_main);
        }

        d->previous_chunk_index = i_chunk;              
    }

        clock_gettime(CLOCK_MONOTONIC, &end);
        double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
        printf("SIM BASELINES time: %.9f seconds\n", elapsed);

        /* Copy the visibility block to host memory. */
        const int i_active = block_index % 2; /* Index of the active buffer. */
        oskar_timer_resume(d->tmr_copy);
       
        struct timespec start_cpy, end_cpy;
        clock_gettime(CLOCK_MONOTONIC, &start_cpy);
	oskar_vis_block_copy(d->vis_block_cpu[i_active], d->vis_block, status);
        clock_gettime(CLOCK_MONOTONIC, &end_cpy);
        double elapsed_cpy = (end_cpy.tv_sec - start_cpy.tv_sec) + (end_cpy.tv_nsec - start_cpy.tv_nsec) / 1e9;
	
	oskar_Mem* vis = oskar_vis_block_cross_correlations(d->vis_block);
	size_t num_elements = oskar_mem_length(vis);
	size_t element_size = oskar_mem_element_size(oskar_mem_type(vis));
	size_t vis_blk_size = num_elements * element_size;
        printf("=================\n");
	printf("Visibility buffer: %zu elements × %zu bytes = %.3f MB\n",
      	 	num_elements,
       		element_size,
       		vis_blk_size / (1024.0 * 1024.0));

        printf("BLK DtoH copy time: %.9f seconds \n", elapsed_cpy);
	printf("Transfer Bandwidth : %.3f GBps \n",  vis_blk_size / (1024.0 * 1024.0 * 1024.0) /elapsed_cpy);
        printf("=================\n");
        cudaMemGetInfo(&free_bytes_after, &total_bytes);
        printf("=================\n");
        printf("[AFTER FINAL VIS COPY]\n");
        printf("VRAM total : %.5f GB\n", total_bytes/ (1024.0 * 1024.0 * 1024.0));
        printf("VRAM used  : %.5f GB\n", (total_bytes - free_bytes_after) / (1024.0 * 1024.0 * 1024.0));

        fprintf(stderr, "[rank 0] Before MPI-transfer condition\n");
        fflush(stderr);	
        #ifdef OSKAR_ENABLE_MPI_TRANSFER
        if (!*status &&
	  getenv("OSKAR_MPI_TRANSFER") &&
          strcmp(getenv("OSKAR_MPI_TRANSFER"), "1") == 0)
        {
	fprintf(stderr, "[rank 0] Before send_gpu_visibilities\n");
        fflush(stderr);
        send_gpu_visibilities(d->vis_block, device_id, block_index, status);
        fprintf(stderr, "[rank 0] After send_gpu_visibilities, status=%d\n", *status);
        fflush(stderr);
	}
        #endif
        //MPI_Send(NULL, 0, MPI_BYTE, 1, 999, MPI_COMM_WORLD);

        oskar_timer_pause(d->tmr_copy);
	oskar_timer_pause(d->tmr_compute);
	
}


static void sim_baselines(oskar_Interferometer* h, DeviceData* d,
        ChannelStreamData* s, const oskar_Sky* sky_in,
        int channel_index_block, int time_index_block,
        int channel_index_sim, int time_index_sim, int* status)
{
    /* Get dimensions from shared telescope and shared output block. */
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

    /*
     * Each channel stream needs its own sky scratch arrays because
     * oskar_sky_scale_flux_with_frequency() modifies scratch flux columns.
     */
    //fprintf(stderr, "STATUS beginning sim_baselines is : %d \n", *status);
    oskar_sky_copy(s->sky, sky_in, status);
    //fprintf(stderr, "STATUS after sky_copy is : %d \n", *status);
    oskar_sky_scale_flux_with_frequency(s->sky, freq, status);
    //fprintf(stderr, "STATUS after scale_flux_freq is : %d \n", *status);

    const oskar_Mem* const src_flux[] = {
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_I_JY, 0),
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_Q_JY, 0),
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_U_JY, 0),
            oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_V_JY, 0)
    };

    /*
     * Per-stream UVW scratch arrays.
     * These must be s->uvw, not d->uvw, otherwise concurrent channels race.
     */
    //fprintf(stderr, "STATUS before oskar_tel_uvw is : %d \n", *status);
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
    
    //fprintf(stderr, "STATUS after oskar_tel_uvw is : %d \n", *status);

    /*
     * Get source direction cosines.
     * If temporary ENU conversion is needed, use per-stream lmn buffers.
     */
    const oskar_Mem* lmn[3];
    //fprintf(stderr, "STATUS after oskar_Mem* lmn[3] is : %d \n", *status);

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
        
	//fprintf(stderr, "STATUS after oskar_convert_apparent_ra_dec is : %d \n", *status);

        lmn[0] = s->lmn[0];
        lmn[1] = s->lmn[1];
        lmn[2] = s->lmn[2];
        //fprintf(stderr, "STATUS after lmn allocation : %d \n", *status);
    }
    else
    {
        lmn[0] = oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_L, 0);
        lmn[1] = oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_M, 0);
        lmn[2] = oskar_sky_column_const(s->sky, OSKAR_SKY_SCRATCH_N, 0);
        //fprintf(stderr, "STATUS after lmn allocation : %d \n", *status);
    }

    /*
     * Per-stream Jones matrices.
     * These must be s->J/E/K/R, not d->J/E/K/R.
     */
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

    //fprintf(stderr, "STATUS after oskar_Mem* source coords is : %d \n", *status);

    oskar_timer_resume(d->tmr_E);
    oskar_evaluate_jones_E(
            s->E, OSKAR_COORDS_REL_DIR, num_src, source_coords,
            oskar_sky_double(s->sky, OSKAR_SKY_REF_RA_RAD),
            oskar_sky_double(s->sky, OSKAR_SKY_REF_DEC_RAD),
            d->tel, time_index_sim, t_start, t_dump, freq,
            s->station_work, status
    );

    //fprintf(stderr, "STATUS after oskar_evaluate_jones_E is : %d \n", *status);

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
	//fprintf(stderr, "STATUS after oskar_evaluate_jones_R is : %d \n", *status);
        oskar_timer_pause(d->tmr_E);

        oskar_timer_resume(d->tmr_join);
        oskar_jones_join(s->R, s->E, s->R, status);
	//fprintf(stderr, "STATUS after oskar_jones_join is : %d \n", *status);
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
    //fprintf(stderr, "STATUS after oskar_evaluate_jones_K is : %d \n", *status);
    oskar_timer_pause(d->tmr_K);

    oskar_timer_resume(d->tmr_join);
    oskar_jones_join(s->J, s->K, s->R ? s->R : s->E, status);
    //fprintf(stderr, "STATUS after oskar_jones_join is : %d \n", *status);
    oskar_timer_pause(d->tmr_join);

    if (oskar_gains_defined(oskar_telescope_gains(d->tel)))
    {
        oskar_gains_evaluate(
                oskar_telescope_gains(d->tel),
                time_index_sim, freq, s->gains, 0, status
        );
        oskar_jones_apply_station_gains(s->J, s->gains, status);
	//fprintf(stderr, "STATUS after oskar_jones_apply_station is : %d \n", *status);
    }

    oskar_jones_apply_cable_length_errors(
            s->J,
            freq,
            oskar_telescope_station_cable_length_error_const(d->tel, 0),
            oskar_telescope_station_cable_length_error_const(d->tel, 1),
            status
    );
    //fprintf(stderr, "STATUS after oskar_jones_apply_cable is : %d \n", *status);

    /*
     * Shared output block is okay because each channel writes to a distinct
     * offset inside d->vis_block.
     */
    const int offset = num_chans_block * time_index_block + channel_index_block;

    oskar_timer_resume(d->tmr_correlate);
    
    //fprintf(stderr, "STATUS before has_auto_correlate is : %d \n", *status);
    
    if (oskar_vis_block_has_auto_correlations(d->vis_block))
    {
        oskar_auto_correlate(
                num_src, s->J, src_flux, num_stations * offset,
                oskar_vis_block_auto_correlations(d->vis_block), status
        );
    }

    //fprintf(stderr, "STATUS before has_cross_correlate is : %d \n", *status);
    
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

	//fprintf(stderr, "[AFTER XCORR CALL] channel=%d stream=%p status=%d\n", channel_index_sim, s->stream, *status);
	//fflush(stderr);

    }

    //oskar_timer_pause(d->tmr_correlate);
}


static unsigned int disp_width(unsigned int v)
{
    return (v >= 100000u) ? 6 : (v >= 10000u) ? 5 : (v >= 1000u) ? 4 :
            (v >= 100u) ? 3 : (v >= 10u) ? 2u : 1u;
    /* return v == 1u ? 1u : (unsigned)log10(v)+1 */
}

#ifdef __cplusplus
}
#endif
