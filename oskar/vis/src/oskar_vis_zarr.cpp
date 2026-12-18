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
 * Name of the MSv4 partition.
 *
 * XRADIO returns this as the key of the Processing Set.
 */
static const char* PARTITION_NAME = "filaments_100pc_0";


/*
 * Helper used to create a Zarr array.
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


/*
 * Create the Zarr output structure.
 */
extern "C"
oskar_Zarr* oskar_vis_header_write_zarr(
        const oskar_VisHeader* header,
        const char* filename,
        int* status)
{
    if (*status) return 0;

    try
    {
        /*
         * ------------------------------------------------------------
         * Basic dimensions
         * ------------------------------------------------------------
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
             pol_type == OSKAR_VIS_POL_TYPE_LINEAR_XX_XY_YX_YY)
                ? 4
                : 1;


        /*
         * ------------------------------------------------------------
         * Create Zarr object
         * ------------------------------------------------------------
         */

        oskar_Zarr* zarr = new oskar_Zarr(filename);


        /*
         * ------------------------------------------------------------
         * Create the MSv4 partition hierarchy
         * ------------------------------------------------------------
         *
         * The MSv4 partition contains three logical datasets:
         *
         *     correlated_xds
         *     antenna_xds
         *     field_and_source_xds_base
         *
         * The latter is currently created as an empty group because
         * this writer does not yet create field/source arrays.
         */

        zarr->hierarchy.create_group(
                std::string("/") + PARTITION_NAME);

        zarr->hierarchy.create_group(
                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds");

        zarr->hierarchy.create_group(
                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds");

        zarr->hierarchy.create_group(
                std::string("/") +
                PARTITION_NAME +
                "/field_and_source_xds_base");


        /*
         * ------------------------------------------------------------
         * Chunk sizes
         * ------------------------------------------------------------
         *
         * MSv4 dimensions:
         *
         *     time
         *     baseline
         *     frequency
         *     polarization
         *
         * We keep one time and one frequency per chunk, while keeping
         * all baselines and polarisations together.
         */

        const std::size_t t_chunk = 1;
        const std::size_t c_chunk = 1;


        /*
         * ============================================================
         * VISIBILITY
         * ============================================================
         *
         * MSv4:
         *
         *     VISIBILITY(
         *         time,
         *         baseline_id,
         *         frequency,
         *         polarization
         *     )
         *
         * dtype:
         *
         *     complex64 = <c8>
         *
         * IMPORTANT:
         *
         * There is NO final real/imaginary dimension.
         */

        zarr->visibility = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/VISIBILITY",

                {
                    num_times,
                    num_baselines,
                    num_channels,
                    num_pols
                },

                {
                    t_chunk,
                    num_baselines,
                    c_chunk,
                    num_pols
                },

                "<c8");


        /*
         * ============================================================
         * FLAG
         * ============================================================
         *
         *     FLAG(
         *         time,
         *         baseline_id,
         *         frequency,
         *         polarization
         *     )
         *
         * bool.
         *
         * Initially all values are false.
         */

        zarr->flag = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/FLAG",

                {
                    num_times,
                    num_baselines,
                    num_channels,
                    num_pols
                },

                {
                    t_chunk,
                    num_baselines,
                    c_chunk,
                    num_pols
                },

                "|b1");


        /*
         * ============================================================
         * WEIGHT
         * ============================================================
         *
         *     WEIGHT(
         *         time,
         *         baseline_id,
         *         frequency,
         *         polarization
         *     )
         *
         * XRADIO example:
         *
         *     float32
         */

        zarr->weight = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/WEIGHT",

                {
                    num_times,
                    num_baselines,
                    num_channels,
                    num_pols
                },

                {
                    t_chunk,
                    num_baselines,
                    c_chunk,
                    num_pols
                },

                "<f4");


        /*
         * ============================================================
         * UVW
         * ============================================================
         *
         *     UVW(
         *         time,
         *         baseline_id,
         *         uvw_label
         *     )
         *
         * uvw_label:
         *
         *     0 = u
         *     1 = v
         *     2 = w
         */

        zarr->uvw = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/UVW",

                {
                    num_times,
                    num_baselines,
                    3
                },

                {
                    t_chunk,
                    num_baselines,
                    3
                },

                "<f8");


        /*
         * ============================================================
         * TIME_CENTROID
         * ============================================================
         *
         *     TIME_CENTROID(
         *         time,
         *         baseline_id
         *     )
         */

        zarr->time_centroid = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/TIME_CENTROID",

                {
                    num_times,
                    num_baselines
                },

                {
                    t_chunk,
                    num_baselines
                },

                "<f8");


        /*
         * ============================================================
         * EFFECTIVE_INTEGRATION_TIME
         * ============================================================
         *
         *     EFFECTIVE_INTEGRATION_TIME(
         *         time,
         *         baseline_id
         *     )
         */

        zarr->effective_integration_time = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/EFFECTIVE_INTEGRATION_TIME",

                {
                    num_times,
                    num_baselines
                },

                {
                    t_chunk,
                    num_baselines
                },

                "<f8");


        /*
         * ============================================================
         * TIME COORDINATE
         * ============================================================
         */

        zarr->time = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/time",

                {
                    num_times
                },

                {
                    t_chunk
                },

                "<f8");


        /*
         * ============================================================
         * FREQUENCY COORDINATE
         * ============================================================
         */

        zarr->frequency = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/frequency",

                {
                    num_channels
                },

                {
                    c_chunk
                },

                "<f8");


        /*
         * ============================================================
         * BASELINE ID
         * ============================================================
         */

        zarr->baseline_id = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/baseline_id",

                {
                    num_baselines
                },

                {
                    num_baselines
                },

                "<i8");


        /*
         * ============================================================
         * BASELINE ANTENNA NAMES
         * ============================================================
         *
         * These are string coordinates:
         *
         *     baseline_antenna1_name(baseline_id)
         *     baseline_antenna2_name(baseline_id)
         *
         * The actual strings must be written later.
         *
         * NOTE:
         * Fixed-width strings require knowing the maximum string
         * length. We use 64 characters here, which is sufficient
         * for names such as:
         *
         *     s0000 (station000)
         */

        zarr->baseline_antenna1_name = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/baseline_antenna1_name",

                {
                    num_baselines
                },

                {
                    num_baselines
                },

                "<U64");


        zarr->baseline_antenna2_name = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/baseline_antenna2_name",

                {
                    num_baselines
                },

                {
                    num_baselines
                },

                "<U64");


        /*
         * ============================================================
         * POLARIZATION
         * ============================================================
         *
         * String coordinate:
         *
         *     polarization(polarization)
         *
         * Example:
         *
         *     XX
         *     XY
         *     YX
         *     YY
         */

        zarr->polarization = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/polarization",

                {
                    num_pols
                },

                {
                    num_pols
                },

                "<U2");


        /*
         * ============================================================
         * UVW LABEL
         * ============================================================
         *
         *     ["u", "v", "w"]
         */

        zarr->uvw_label = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/correlated_xds/uvw_label",

                {
                    3
                },

                {
                    3
                },

                "<U1");


        /*
         * ============================================================
         * ANTENNA DATASET
         * ============================================================
         *
         * XRADIO exposes this as:
         *
         *     antenna_xds
         *
         * with dimensions:
         *
         *     antenna_name
         *     cartesian_pos_label
         *     receptor_label
         *
         * All antenna arrays are therefore stored under:
         *
         *     /filaments_100pc_0/antenna_xds/
         */


        /*
         * antenna_name
         */

        zarr->antenna_name = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/antenna_name",

                {
                    num_stations
                },

                {
                    num_stations
                },

                "<U64");


        /*
         * ANTENNA_POSITION
         *
         *     [antenna_name, cartesian_pos_label]
         */

        zarr->antenna_position = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/ANTENNA_POSITION",

                {
                    num_stations,
                    3
                },

                {
                    num_stations,
                    3
                },

                "<f8");


        /*
         * ANTENNA_DISH_DIAMETER
         */

        zarr->antenna_dish_diameter = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/ANTENNA_DISH_DIAMETER",

                {
                    num_stations
                },

                {
                    num_stations
                },

                "<f8");


        /*
         * ANTENNA_RECEPTOR_ANGLE
         *
         * Two receptors per antenna.
         */

        zarr->antenna_receptor_angle = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/ANTENNA_RECEPTOR_ANGLE",

                {
                    num_stations,
                    2
                },

                {
                    num_stations,
                    2
                },

                "<f8");


        /*
         * cartesian_pos_label
         *
         *     ["x", "y", "z"]
         */

        zarr->cartesian_pos_label = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/cartesian_pos_label",

                {
                    3
                },

                {
                    3
                },

                "<U1");


        /*
         * receptor_label
         *
         *     ["pol_0", "pol_1"]
         */

        zarr->receptor_label = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/receptor_label",

                {
                    2
                },

                {
                    2
                },

                "<U5");


        /*
         * Additional antenna coordinates.
         */

        zarr->antenna_mount = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/mount",

                {
                    num_stations
                },

                {
                    num_stations
                },

                "<U5");


        zarr->antenna_polarization_type = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/polarization_type",

                {
                    num_stations,
                    2
                },

                {
                    num_stations,
                    2
                },

                "<U1");


        zarr->antenna_station = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/station",

                {
                    num_stations
                },

                {
                    num_stations
                },

                "<U5");


        zarr->antenna_telescope_name = create_array(
                zarr,

                std::string("/") +
                PARTITION_NAME +
                "/antenna_xds/telescope_name",

                {
                    num_stations
                },

                {
                    num_stations
                },

                "<U64");


        /*
         * ============================================================
         * Mark arrays as available
         * ============================================================
         */

        zarr->have_visibility = true;
        zarr->have_uvw = true;

        zarr->have_flag = true;
        zarr->have_weight = true;

        zarr->have_time_centroid = true;
        zarr->have_effective_integration_time = true;

        zarr->have_time = true;
        zarr->have_frequency = true;
        zarr->have_polarization = true;

        zarr->have_baseline_id = true;
        zarr->have_baseline_antenna_names = true;
        zarr->have_uvw_label = true;

        zarr->have_antenna = true;


        /*
         * ------------------------------------------------------------
         * Return
         * ------------------------------------------------------------
         */

        return zarr;
    }
    catch (const std::exception& e)
    {
        fprintf(stderr,
                "ZARR ERROR: %s\n",
                e.what());

        *status = OSKAR_ERR_FILE_IO;

        return 0;
    }
}


/*
 * Free the Zarr writer.
 */
extern "C"
void oskar_vis_zarr_free(oskar_Zarr* zarr)
{
    delete zarr;
}
