#ifndef OSKAR_ZARR_PRIVATE_HPP_
#define OSKAR_ZARR_PRIVATE_HPP_

#include <xtensor-zarr/xzarr_hierarchy.hpp>
#include <xtensor-zarr/xzarr_file_system_store.hpp>

struct oskar_Zarr
{
    xt::xzarr_file_system_store store;
    decltype(xt::create_zarr_hierarchy(store)) hierarchy;

    /*
     * Zarr arrays.
     *
     * Visibility arrays use:
     *
     *   [time, channel, baseline/station, polarisation, real_imag]
     *
     * UVW arrays use:
     *
     *   [time, baseline/station]
     */
    xt::zarray cross_correlations;
    xt::zarray auto_correlations;

    xt::zarray baseline_u;
    xt::zarray baseline_v;
    xt::zarray baseline_w;

    xt::zarray station_u;
    xt::zarray station_v;
    xt::zarray station_w;

    bool have_cross;
    bool have_auto;
    bool have_baseline_uvw;
    bool have_station_uvw;

    explicit oskar_Zarr(const char* filename)
        : store(filename),
          hierarchy(xt::create_zarr_hierarchy(store)),
          have_cross(false),
          have_auto(false),
          have_baseline_uvw(false),
          have_station_uvw(false)
    {
    }
};

#endif
