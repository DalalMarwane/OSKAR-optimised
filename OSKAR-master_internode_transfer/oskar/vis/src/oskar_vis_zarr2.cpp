/*
 * Copyright (c) 2026, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

#include <exception>
#include <stdio.h>
#include "../oskar_vis_zarr.h"
#include "oskar_zarr_private.hpp"
#include "vis/oskar_vis_header.h"
#include <vector>
#include <string>

#include <xtensor-zarr/xzarr_hierarchy.hpp>
#include <xtensor-zarr/xzarr_file_system_store.hpp>
#include <xtensor-io/xio_binary.hpp>

#include <nlohmann/json.hpp>


/*
 * Internal C++ representation of an OSKAR Zarr output.
 */


static xt::zarray create_array(
        oskar_Zarr* zarr,
        const std::string& path,
        const std::vector<std::size_t>& shape,
        const std::vector<std::size_t>& chunks,
        const std::string& dtype)
{

    return zarr->hierarchy.create_array(
            path,
            shape,
            chunks,
            dtype);
}


extern "C"
oskar_Zarr* oskar_vis_header_write_zarr(
        const oskar_VisHeader* header,
        const char* filename,
        int* status)
{
    fprintf(stderr,
        "[ZARR DEBUG] ENTER oskar_vis_header_write_zarr: filename=%s\n",
        filename);

    if (*status) return 0;

    try
    {
        /*
         * These values describe the complete visibility dataset.
         *
         * Replace these accessor names only if your particular OSKAR
         * version uses different header accessor names.
         */
const std::size_t num_times =
        oskar_vis_header_num_times_total(header);

const std::size_t num_channels =
        oskar_vis_header_num_channels_total(header);

const std::size_t num_stations =
        oskar_vis_header_num_stations(header);

const std::size_t num_baselines =
        num_stations * (num_stations - 1) / 2;

const int pol_type =
        oskar_vis_header_pol_type(header);

const std::size_t num_pols =
        (pol_type == OSKAR_VIS_POL_TYPE_STOKES_I_Q_U_V ||
         pol_type == OSKAR_VIS_POL_TYPE_LINEAR_XX_XY_YX_YY) ? 4 : 1;


        fprintf(stderr, "[ZARR DEBUG] Before oskar_Zarr constructor\n");

	oskar_Zarr* zarr = new oskar_Zarr(filename);

	fprintf(stderr, "[ZARR DEBUG] After oskar_Zarr constructor\n");
        /*
         * We deliberately chunk along time/channel/block boundaries.
         *
         * For the first implementation, one time/channel plane is a
         * simple and safe choice.
         */
        const std::size_t t_chunk = 1;
        const std::size_t c_chunk = 1;

        /*
         * Cross-correlations.
         *
         * Final dimension:
         *
         *     0 = real
         *     1 = imaginary
         */
        fprintf(stderr, "[ZARR DEBUG] Before cross_correlations create_array\n");
	zarr->cross_correlations = create_array(
                zarr,
                "/visibility/cross_correlations",
                {
                    num_times,
                    num_channels,
                    num_baselines,
                    num_pols,
                    2
                },
                {
                    t_chunk,
                    c_chunk,
                    num_baselines,
                    num_pols,
                    2
                },
                "<f4");
	fprintf(stderr, "[ZARR DEBUG] After cross_correlations create_array\n");

        fprintf(stderr, "[ZARR DEBUG] Before cross_correlations create_array\n");
	zarr->auto_correlations = create_array(
                zarr,
                "/visibility/auto_correlations",
                {
                    num_times,
                    num_channels,
                    num_stations,
                    num_pols,
                    2
                },
                {
                    t_chunk,
                    c_chunk,
                    num_stations,
                    num_pols,
                    2
                },
                "<f4");
        fprintf(stderr, "[ZARR DEBUG] After cross_correlations create_array\n");

        zarr->baseline_u = create_array(
                zarr,
                "/uvw/baseline/u",
                {num_times, num_baselines},
                {t_chunk, num_baselines},
                "<f4");

        zarr->baseline_v = create_array(
                zarr,
                "/uvw/baseline/v",
                {num_times, num_baselines},
                {t_chunk, num_baselines},
                "<f4");

        zarr->baseline_w = create_array(
                zarr,
                "/uvw/baseline/w",
                {num_times, num_baselines},
                {t_chunk, num_baselines},
                "<f4");

        zarr->station_u = create_array(
                zarr,
                "/uvw/station/u",
                {num_times, num_stations},
                {t_chunk, num_stations},
                "<f4");

        zarr->station_v = create_array(
                zarr,
                "/uvw/station/v",
                {num_times, num_stations},
                {t_chunk, num_stations},
                "<f4");

        zarr->station_w = create_array(
                zarr,
                "/uvw/station/w",
                {num_times, num_stations},
                {t_chunk, num_stations},
                "<f4");

        zarr->have_cross = true;
        zarr->have_auto = true;
        zarr->have_baseline_uvw = true;
        zarr->have_station_uvw = true;

        return zarr;
    }
    catch (const std::exception& e)
    {
    fprintf(stderr,
            "[ZARR DEBUG] EXCEPTION: %s\n",
            e.what());

    *status = OSKAR_ERR_FILE_IO;
    return 0;
    }


}


extern "C"
void oskar_vis_zarr_free(oskar_Zarr* zarr)
{
    delete zarr;
}
