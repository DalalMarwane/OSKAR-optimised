#ifndef OSKAR_ZARR_PRIVATE_HPP_
#define OSKAR_ZARR_PRIVATE_HPP_

#include <xtensor-zarr/xzarr_hierarchy.hpp>
#include <xtensor-zarr/xzarr_file_system_store.hpp>


struct oskar_Zarr
{
    /*
     * ------------------------------------------------------------
     * Zarr store and hierarchy
     * ------------------------------------------------------------
     */

    xt::xzarr_file_system_store store;

    decltype(xt::create_zarr_hierarchy(store)) hierarchy;


    /*
     * ------------------------------------------------------------
     * Main MSv4 visibility data
     * ------------------------------------------------------------
     *
     * MSv4 layout:
     *
     *     [time, baseline, frequency, polarization]
     *
     * The Zarr array is a complex-valued array.
     *
     * Unlike the previous implementation, there is NO
     * separate [real, imaginary] dimension.
     */

    xt::zarray visibility;


    /*
     * ------------------------------------------------------------
     * UVW
     * ------------------------------------------------------------
     *
     * MSv4 layout:
     *
     *     [time, baseline, uvw_label]
     *
     * uvw_label:
     *
     *     0 = U
     *     1 = V
     *     2 = W
     */

    xt::zarray uvw;


    /*
     * ------------------------------------------------------------
     * Additional MSv4 data variables
     * ------------------------------------------------------------
     *
     * All have dimensions:
     *
     *     FLAG:
     *         [time, baseline, frequency, polarization]
     *
     *     WEIGHT:
     *         [time, baseline, frequency, polarization]
     *
     * TIME_CENTROID:
     *         [time, baseline]
     *
     * EFFECTIVE_INTEGRATION_TIME:
     *         [time, baseline]
     */

    xt::zarray flag;
    xt::zarray weight;

    xt::zarray time_centroid;
    xt::zarray effective_integration_time;


    /*
     * ------------------------------------------------------------
     * Coordinates
     * ------------------------------------------------------------
     *
     * time:
     *
     *     [time]
     *
     * frequency:
     *
     *     [frequency]
     *
     * polarization:
     *
     *     [polarization]
     *
     * baseline_id:
     *
     *     [baseline_id]
     *
     * baseline_antenna1_name:
     *
     *     [baseline_id]
     *
     * baseline_antenna2_name:
     *
     *     [baseline_id]
     *
     * uvw_label:
     *
     *     [uvw_label]
     */

    xt::zarray time;
    xt::zarray frequency;
    xt::zarray polarization;

    xt::zarray baseline_id;

    xt::zarray baseline_antenna1_name;
    xt::zarray baseline_antenna2_name;

    xt::zarray uvw_label;


    /*
     * ------------------------------------------------------------
     * Antenna information
     * ------------------------------------------------------------
     *
     * These correspond to the antenna_xds contained in the
     * MeasurementSetXds attributes.
     *
     * antenna_name:
     *     [antenna_name]
     *
     * ANTENNA_POSITION:
     *     [antenna_name, cartesian_pos_label]
     *
     * ANTENNA_DISH_DIAMETER:
     *     [antenna_name]
     *
     * ANTENNA_RECEPTOR_ANGLE:
     *     [antenna_name, receptor_label]
     *
     * cartesian_pos_label:
     *     [x, y, z]
     *
     * receptor_label:
     *     [pol_0, pol_1]
     */

    xt::zarray antenna_name;

    xt::zarray antenna_position;
    xt::zarray antenna_dish_diameter;
    xt::zarray antenna_receptor_angle;

    xt::zarray cartesian_pos_label;
    xt::zarray receptor_label;

    xt::zarray antenna_mount;
    xt::zarray antenna_polarization_type;
    xt::zarray antenna_station;
    xt::zarray antenna_telescope_name;


    /*
     * ------------------------------------------------------------
     * State flags
     * ------------------------------------------------------------
     */

    bool have_visibility;
    bool have_uvw;

    bool have_flag;
    bool have_weight;

    bool have_time_centroid;
    bool have_effective_integration_time;

    bool have_time;
    bool have_frequency;
    bool have_polarization;

    bool have_baseline_id;
    bool have_baseline_antenna_names;
    bool have_uvw_label;

    bool have_antenna;


    /*
     * ------------------------------------------------------------
     * Constructor
     * ------------------------------------------------------------
     */

    explicit oskar_Zarr(const char* filename)
        : store(filename),
          hierarchy(xt::create_zarr_hierarchy(store)),

          have_visibility(false),
          have_uvw(false),

          have_flag(false),
          have_weight(false),

          have_time_centroid(false),
          have_effective_integration_time(false),

          have_time(false),
          have_frequency(false),
          have_polarization(false),

          have_baseline_id(false),
          have_baseline_antenna_names(false),
          have_uvw_label(false),

          have_antenna(false)
    {
    }
};

#endif
