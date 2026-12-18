#ifdef OSKAR_HAVE_CUDA
#include <cuda_runtime_api.h>
#endif

/*
 * Copyright (c) 2011-2025, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

#include "convert/oskar_convert_any_to_enu_directions.h"
#include "convert/oskar_convert_enu_directions_to_theta_phi.h"
#include "convert/oskar_convert_mjd_to_gast_fast.h"
#include "interferometer/oskar_evaluate_jones_E.h"
#include "interferometer/oskar_jones_accessors.h"
#include "math/oskar_cmath.h"
#include "telescope/station/oskar_blank_below_horizon.h"
#include "telescope/station/private_station_work.h"

#include "utility/oskar_cuda_stream.h"




#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

static void oskar_evaluate_element_beams_harp(
        oskar_Harp* harp_data,
        int coord_type,
        int num_points,
        const oskar_Mem* const source_coords[3],
        double ref_lon_rad,
        double ref_lat_rad,
        oskar_Telescope* tel,
        double time_mjd_utc,
        double frequency_hz,
        oskar_StationWork* work,
        oskar_Mem* beam,
        int* status)
{
    int dim = 0, feed = 0, i_station = 0;
    oskar_Mem *enu[] = {0, 0, 0}, *theta = 0, *phi_x = 0, *phi_y = 0;

    /* Get source ENU coordinates. */
    for (dim = 0; dim < 3; ++dim)
    {
        enu[dim] = oskar_station_work_enu_direction(
                work, dim, num_points + 1, status);
    }
    const double gast_rad = oskar_convert_mjd_to_gast_fast(time_mjd_utc);
    const double lst_rad = gast_rad + oskar_telescope_lon_rad(tel);
    const double lat_rad = oskar_telescope_lat_rad(tel);
    oskar_convert_any_to_enu_directions(coord_type,
            num_points, source_coords, ref_lon_rad, ref_lat_rad,
            lst_rad, lat_rad, enu, status);

    /* Get theta and phi directions. */
    theta = work->theta_modified;
    phi_x = work->phi_x;
    phi_y = work->phi_y;
    oskar_mem_ensure(theta, num_points, status);
    oskar_mem_ensure(phi_x, num_points, status);
    oskar_mem_ensure(phi_y, num_points, status);
    oskar_convert_enu_directions_to_theta_phi(
                    0, num_points, enu[0], enu[1], enu[2], 0,
                    0.0, M_PI / 2.0, theta, phi_x, phi_y, status);
    oskar_harp_evaluate_smodes(harp_data, num_points, theta, phi_x,
            work->poly, work->ee, work->qq, work->dd,
            work->pth, work->pph, status);

    /* Evaluate all the element beams. */
    const int num_stations = oskar_telescope_num_stations(tel);
    for (feed = 0; feed < 2; ++feed)
    {
        oskar_harp_evaluate_element_beams(harp_data,
                num_points, theta, phi_x, frequency_hz,
                feed, num_stations,
                oskar_telescope_station_true_enu_metres_const(tel, 0),
                oskar_telescope_station_true_enu_metres_const(tel, 1),
                oskar_telescope_station_true_enu_metres_const(tel, 2),
                work->pth, work->pph, work->phase_fac,
                0, beam, status);
    }
    for (i_station = 0; i_station < num_stations; ++i_station)
    {
        const int offset_out = i_station * num_points;
        oskar_blank_below_horizon(0, num_points, enu[2],
                offset_out, beam, status);
    }
}



#ifdef OSKAR_HAVE_CUDA


static int prepare_station_streams(
        oskar_StationWork* work,
        void* parent,
        int num_lanes,
        int* status)
{
    cudaError_t err;
    cudaEvent_t event;

    if (*status) return 0;

    /* Allocate one independent workspace and stream per lane. */
    for (int lane = 1; lane < num_lanes; ++lane)
    {
        const int k = lane - 1;

        if (!work->station_extra_work[k])
        {
            work->station_extra_work[k] =
                    oskar_station_work_create(
                        oskar_mem_type(work->temp_dir_in[0]),
                        OSKAR_GPU, status);

            if (*status) return 0;
        }

        if (!work->station_extra_stream[k])
        {
            work->station_extra_stream[k] =
                    oskar_cuda_stream_create(status);

            if (*status) return 0;

            if (!work->station_extra_stream[k])
            {
                *status = OSKAR_ERR_MEMORY_ALLOC_FAILURE;
                return 0;
            }

            fprintf(stderr,
                    "[STATION STREAMS] parent=%p lane=%d/%d auxiliary=%p\n",
                    parent, lane, num_lanes,
                    work->station_extra_stream[k]);
        }

        if (!work->station_done_event[k])
        {
            err = cudaEventCreateWithFlags(
                    &event, cudaEventDisableTiming);

            if (err != cudaSuccess)
            {
                *status = (int)err;
                return 0;
            }

            work->station_done_event[k] = (void*)event;
        }
    }

    /* One shared event indicates that all input data are ready. */
    if (!work->station_ready_event)
    {
        err = cudaEventCreateWithFlags(
                &event, cudaEventDisableTiming);

        if (err != cudaSuccess)
        {
            *status = (int)err;
            return 0;
        }

        work->station_ready_event = (void*)event;
    }

    err = cudaEventRecord(
            (cudaEvent_t)work->station_ready_event,
            (cudaStream_t)parent);

    if (err != cudaSuccess)
    {
        *status = (int)err;
        return 0;
    }

    /* Every auxiliary lane waits for the same input-ready event. */
    for (int lane = 1; lane < num_lanes; ++lane)
    {
        err = cudaStreamWaitEvent(
                (cudaStream_t)work->station_extra_stream[lane - 1],
                (cudaEvent_t)work->station_ready_event,
                0);

        if (err != cudaSuccess)
        {
            *status = (int)err;
            return 0;
        }
    }

    return 1;
}


#endif


#ifdef OSKAR_HAVE_CUDA

typedef struct
{
    oskar_Jones* E;
    oskar_Telescope* tel;
    oskar_StationWork* work;

    const oskar_Mem* const* source_coords;

    void* stream;

    int device;
    int first;
    int num_lanes;
    int num_stations;
    int num_sources;
    int coord_type;
    int num_points;
    int time_index;
    int status;

    double ref_lon_rad;
    double ref_lat_rad;
    double time_start_mjd_utc;
    double time_mjd_utc;
    double frequency_hz;

} StationLaneArgs;


static void* submit_station_lane(void* arg)
{
    StationLaneArgs* a = (StationLaneArgs*)arg;

    /* CUDA device selection is host-thread specific. */
    if (a->first > 0)
    {
        cudaError_t err = cudaSetDevice(a->device);

        if (err != cudaSuccess)
        {
            a->status = (int)err;
            return NULL;
        }
    }

    /* Stream selection is also thread-local in OSKAR. */
    oskar_cuda_stream_set_current(a->stream);

    /* Submit even or odd stations independently. */
    for (int i = a->first;
         i < a->num_stations && !a->status;
         i += a->num_lanes)
    {
        oskar_station_beam(
                oskar_telescope_station(a->tel, i),
                a->work,
                a->coord_type,
                a->num_points,
                a->source_coords,
                a->ref_lon_rad,
                a->ref_lat_rad,
                oskar_telescope_phase_centre_coord_type(a->tel),
                oskar_telescope_phase_centre_longitude_rad(a->tel),
                oskar_telescope_phase_centre_latitude_rad(a->tel),
                a->time_index,
                a->time_start_mjd_utc,
                a->time_mjd_utc,
                a->frequency_hz,
                i * a->num_sources,
                oskar_jones_mem(a->E),
                &a->status);
    }

    return NULL;
}

#endif

/* NOLINTNEXTLINE(readability-identifier-naming) */
void oskar_evaluate_jones_E(
        oskar_Jones* E,
        int coord_type,
        int num_points,
        const oskar_Mem* const source_coords[3],
        double ref_lon_rad,
        double ref_lat_rad,
        oskar_Telescope* tel,
        int time_index,
        double time_start_mjd_utc,
        double time_mjd_utc,
        double frequency_hz,
        oskar_StationWork* work,
        int* status)
{
    int i = 0, j = 0;
    if (*status) return;
    const int num_stations = oskar_telescope_num_stations(tel);
    const int num_sources = oskar_jones_num_sources(E);
    if (num_stations == 0)
    {
        *status = OSKAR_ERR_MEMORY_NOT_ALLOCATED;
        return;
    }
    if (num_stations != oskar_jones_num_stations(E))
    {
        *status = OSKAR_ERR_DIMENSION_MISMATCH;
        return;
    }

    /* Check if HARP data exist. */
    oskar_Harp* harp_data = oskar_telescope_harp_data(tel, frequency_hz);
    if (harp_data)
    {
        oskar_evaluate_element_beams_harp(harp_data, coord_type, num_points,
                source_coords, ref_lon_rad, ref_lat_rad, tel, time_mjd_utc,
                frequency_hz, work, oskar_jones_mem(E), status);
    }

    else if (!oskar_telescope_allow_station_beam_duplication(tel))
    {
        int parallel_done = 0;

#ifdef OSKAR_HAVE_CUDA
        void* parent_stream = oskar_cuda_stream_get_current();

        int num_lanes = 1;
        const char* mode = getenv("OSKAR_STATION_STREAMS");

        if (mode)
        {
            char* end = NULL;
            long requested = strtol(mode, &end, 10);

            if (end == mode || *end != '\0' ||
                    requested < 1 ||
                    requested > OSKAR_MAX_STATION_LANES)
            {
                fprintf(stderr,
                        "OSKAR_STATION_STREAMS must be between 1 and %d\n",
                        OSKAR_MAX_STATION_LANES);

                *status = OSKAR_ERR_OUT_OF_RANGE;
                return;
            }

            num_lanes = (int)requested;
        }

        if (num_lanes > num_stations)
            num_lanes = num_stations;

        if (num_lanes > 1 &&
                parent_stream &&
                work->screen_type == 'N' &&
                oskar_mem_location(oskar_jones_mem(E)) == OSKAR_GPU)
        {
            StationLaneArgs args[OSKAR_MAX_STATION_LANES] = {{0}};
            pthread_t threads[OSKAR_MAX_STATION_LANES];
            int started[OSKAR_MAX_STATION_LANES] = {0};

            cudaError_t err =
                    cudaGetDevice(&args[0].device);

            if (err != cudaSuccess)
            {
                *status = (int)err;
                return;
            }

            if (!prepare_station_streams(
                    work, parent_stream, num_lanes, status))
                return;

            /* Lane 0 uses the existing channel stream. */
            args[0].E = E;
            args[0].tel = tel;
            args[0].work = work;
            args[0].source_coords = source_coords;
            args[0].stream = parent_stream;

            args[0].first = 0;
            args[0].num_lanes = num_lanes;
            args[0].num_stations = num_stations;
            args[0].num_sources = num_sources;
            args[0].coord_type = coord_type;
            args[0].num_points = num_points;
            args[0].time_index = time_index;

            args[0].ref_lon_rad = ref_lon_rad;
            args[0].ref_lat_rad = ref_lat_rad;
            args[0].time_start_mjd_utc = time_start_mjd_utc;
            args[0].time_mjd_utc = time_mjd_utc;
            args[0].frequency_hz = frequency_hz;

            /* Create one CPU submission worker per auxiliary lane. */
            for (int lane = 1; lane < num_lanes; ++lane)
            {
                args[lane] = args[0];

                args[lane].first = lane;
                args[lane].work =
                        work->station_extra_work[lane - 1];

                args[lane].stream =
                        work->station_extra_stream[lane - 1];

                if (pthread_create(
                        &threads[lane],
                        NULL,
                        submit_station_lane,
                        &args[lane]) == 0)
                {
                    started[lane] = 1;
                }
                else
                {
                    /* Safe fallback for a failed CPU thread creation. */
                    fprintf(stderr,
                            "Station worker %d unavailable; "
                            "submitting from parent thread.\n", lane);

                    submit_station_lane(&args[lane]);
                }
            }

            /* Original CPU thread submits lane 0. */
            submit_station_lane(&args[0]);

            /* Wait for all CPU submission threads to finish. */
            for (int lane = 1; lane < num_lanes; ++lane)
            {
                if (started[lane])
                {
                    if (pthread_join(threads[lane], NULL) != 0)
                    {
                        fprintf(stderr,
                                "Station worker join failed.\n");
                        abort();
                    }
                }
            }

            /* Collect errors without sharing status across threads. */
            for (int lane = 0; lane < num_lanes; ++lane)
            {
                if (!*status && args[lane].status)
                    *status = args[lane].status;
            }

            /* Restore original channel stream. */
            oskar_cuda_stream_set_current(parent_stream);

            /* Parent stream waits for every auxiliary lane. */
            for (int lane = 1; lane < num_lanes && !*status; ++lane)
            {
                const int k = lane - 1;

                err = cudaEventRecord(
                        (cudaEvent_t)work->station_done_event[k],
                        (cudaStream_t)work->station_extra_stream[k]);

                if (err == cudaSuccess)
                {
                    err = cudaStreamWaitEvent(
                            (cudaStream_t)parent_stream,
                            (cudaEvent_t)work->station_done_event[k],
                            0);
                }

                if (err != cudaSuccess)
                    *status = (int)err;
            }

            /* Drain submitted work if an error occurred. */
            if (*status)
            {
                cudaStreamSynchronize((cudaStream_t)parent_stream);

                for (int lane = 1; lane < num_lanes; ++lane)
                {
                    cudaStreamSynchronize(
                            (cudaStream_t)
                            work->station_extra_stream[lane - 1]);
                }
            }

            parallel_done = 1;
        }
#endif

        /* Original single-lane execution path. */
        if (!parallel_done)
        {
            for (i = 0; i < num_stations; ++i)
            {
                oskar_station_beam(
                        oskar_telescope_station(tel, i),
                        work, coord_type, num_points, source_coords,
                        ref_lon_rad, ref_lat_rad,
                        oskar_telescope_phase_centre_coord_type(tel),
                        oskar_telescope_phase_centre_longitude_rad(tel),
                        oskar_telescope_phase_centre_latitude_rad(tel),
                        time_index, time_start_mjd_utc, time_mjd_utc,
                        frequency_hz, i * num_sources,
                        oskar_jones_mem(E), status);
            }
        }
    }

    else
    {
        /* Keep track of which station models have been evaluated. */
        int num_models_evaluated = 0;
        int *models_evaluated = 0, *model_offsets = 0;
        const int* type_map = oskar_mem_int_const(
                oskar_telescope_station_type_map_const(tel), status);
        for (i = 0; i < num_stations; ++i)
        {
            int station_to_copy = -1;
            const int station_model_type = type_map[i];
            for (j = 0; j < num_models_evaluated; ++j)
            {
                if (models_evaluated[j] == station_model_type)
                {
                    station_to_copy = model_offsets[j];
                    break;
                }
            }
            if (station_to_copy >= 0)
            {
                oskar_mem_copy_contents_async(
                        oskar_jones_mem(E), oskar_jones_mem(E),
                        (size_t)(i * num_sources),               /* Dest. */
                        (size_t)(station_to_copy * num_sources), /* Source. */
                        (size_t)num_sources, status);
            }
            else
            {
                oskar_station_beam(
                        oskar_telescope_station(tel, station_model_type),
                        work, coord_type, num_points, source_coords,
                        ref_lon_rad, ref_lat_rad,
                        oskar_telescope_phase_centre_coord_type(tel),
                        oskar_telescope_phase_centre_longitude_rad(tel),
                        oskar_telescope_phase_centre_latitude_rad(tel),
                        time_index, time_start_mjd_utc, time_mjd_utc,
                        frequency_hz, i * num_sources, oskar_jones_mem(E),
                        status
                );
                num_models_evaluated++;
                models_evaluated = (int*) realloc(models_evaluated,
                        num_models_evaluated * sizeof(int));
                model_offsets = (int*) realloc(model_offsets,
                        num_models_evaluated * sizeof(int));
                models_evaluated[num_models_evaluated - 1] = station_model_type;
                model_offsets[num_models_evaluated - 1] = i;
            }
        }
        free(models_evaluated);
        free(model_offsets);
    }
}

#ifdef __cplusplus
}
#endif
