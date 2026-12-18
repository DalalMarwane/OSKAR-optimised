/*
 * Copyright (c) 2011-2025, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

#ifndef OSKAR_PRIVATE_INTERFEROMETER_H_
#define OSKAR_PRIVATE_INTERFEROMETER_H_

#include <binary/oskar_binary.h>
#include <interferometer/oskar_jones.h>
#include <log/oskar_log.h>
#include <mem/oskar_mem.h>
#include <ms/oskar_measurement_set.h>
#include <sky/oskar_sky.h>
#include <telescope/oskar_telescope.h>
#include <utility/oskar_thread.h>
#include <utility/oskar_timer.h>
#include <vis/oskar_vis_block.h>
#include <vis/oskar_vis_header.h>


#define OSKAR_NUM_CHANNEL_STREAMS 2

struct ChannelStreamData
{
    void* stream;

    oskar_Sky* sky;
    oskar_Mem *lmn[3], *uvw[3];
    oskar_Jones *J, *R, *E, *K;
    oskar_Mem *gains;
    oskar_StationWork* station_work;
};
typedef struct ChannelStreamData ChannelStreamData;

struct DeviceData
{
    /* Host memory. */
    oskar_VisBlock* vis_block_cpu[2];

    /* Device memory. */
    int previous_chunk_index;
    oskar_VisBlock* vis_block;

    oskar_Sky* chunk;
    oskar_Sky* chunk_clip;
    oskar_Telescope* tel;

    /*
     * Per-channel-stream private workspaces.
     * Each CUDA stream must have its own scratch buffers to avoid races.
     */
    ChannelStreamData chan_stream[OSKAR_NUM_CHANNEL_STREAMS];

    /*
     * Legacy fields can be kept temporarily if other parts of OSKAR still use
     * them, but sim_baselines() below should use chan_stream[s].
     */
    oskar_Mem *lmn[3], *uvw[3];
    oskar_Jones *J, *R, *E, *K;
    oskar_Mem *gains;
    oskar_StationWork* station_work;

    /* Timers. */
    oskar_Timer* tmr_compute;
    oskar_Timer* tmr_copy;
    oskar_Timer* tmr_clip;
    oskar_Timer* tmr_correlate;
    oskar_Timer* tmr_join;
    oskar_Timer* tmr_E;
    oskar_Timer* tmr_K;

    /* Main CUDA stream, kept for compatibility. */
    void* stream_main;
};
typedef struct DeviceData DeviceData;

struct oskar_Interferometer
{
    /* Settings. */
    int prec, num_devices, num_gpus_avail, dev_loc, num_gpus, *gpu_ids;
    int num_channels, num_time_steps;
    int max_sources_per_chunk, max_times_per_block, max_channels_per_block;
    int apply_horizon_clip, force_polarised_ms, zero_failed_gaussians;
    int coords_only, ignore_w_components;
    int casa_phase_convention;
    double freq_start_hz, freq_inc_hz, time_start_mjd_utc, time_inc_sec;
    double source_min_jy, source_max_jy;
    double ms_dish_diameter;
    char correlation_type, *vis_name, *ms_name, *zarr_name, *settings_path;
    //char correlation_type, *vis_name, *ms_name, *settings_path;

    /* State. */
    int init_sky, work_unit_index;
    oskar_Mutex* mutex;
    oskar_Barrier* barrier;
    oskar_Log* log;

    /* Sky model and telescope model. */
    int num_sources_total, num_sky_chunks;
    oskar_Sky** sky_chunks;
    oskar_Telescope* tel;

    /* Output data and file handles. */
    oskar_VisHeader* header;
    oskar_MeasurementSet* ms;
    oskar_Binary* vis;
    oskar_Zarr* zarr;
    oskar_Mem *temp;
    oskar_Timer* tmr_sim;   /* The total time for the simulation. */
    oskar_Timer* tmr_write; /* The time spent writing vis blocks. */

    /* Array of DeviceData structures, one per compute device. */
    DeviceData* d;
};
#ifndef OSKAR_INTERFEROMETER_TYPEDEF_
#define OSKAR_INTERFEROMETER_TYPEDEF_
typedef struct oskar_Interferometer oskar_Interferometer;
#endif

#endif /* include guard */
