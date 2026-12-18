/*
 * Copyright (c) 2026, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

#include "../oskar_vis_zarr.h"
#include "oskar_zarr_private.hpp"

#include <memory>
#include <vector>
#include <cstddef>
#include <complex>

#include <xtensor/xadapt.hpp>
#include <xtensor/xview.hpp>

#include <mem/oskar_mem.h>
#include <vis/oskar_vis_block.h>


template <typename T>
static void write_visibility_data(
        xt::zarray& array,
        const T* data,
        std::size_t start_time,
        std::size_t start_channel,
        std::size_t num_times,
        std::size_t num_channels,
        std::size_t num_baselines,
        std::size_t num_pols)
{
    const std::size_t n =
            num_times *
            num_channels *
            num_baselines *
            num_pols *
            2;

    auto source = xt::adapt(
            data,
            n,
            xt::no_ownership(),
            std::vector<std::size_t>{
                num_times,
                num_channels,
                num_baselines,
                num_pols,
                2
            });

    /*
     * Convert the OSKAR layout:
     *
     *   [time][channel][baseline][pol][real/imag]
     *
     * into:
     *
     *   [time][baseline][channel][pol]
     */

    for (std::size_t t = 0; t < num_times; ++t)
    {
        for (std::size_t c = 0; c < num_channels; ++c)
        {
            /*
             * Build one Zarr chunk:
             *
             *   [1][num_baselines][1][num_pols]
             *
             * directly from the OSKAR input.
             *
             * We deliberately do not use xt::view() here because
             * this version of xtensor has compatibility issues with
             * xview expressions in this context.
             */

            std::vector<std::complex<T>> complex_data(
                    num_baselines * num_pols);

            for (std::size_t b = 0; b < num_baselines; ++b)
            {
                for (std::size_t p = 0; p < num_pols; ++p)
                {
                    complex_data[
                            b * num_pols + p] =
                            std::complex<T>(
                                    source(t, c, b, p, 0),
                                    source(t, c, b, p, 1));
                }
            }

            /*
             * Give the chunk the shape:
             *
             *   [1][baseline][1][polarization]
             */

            auto complex_view =
                    xt::adapt(
                            complex_data,
                            std::vector<std::size_t>{
                                1,
                                num_baselines,
                                1,
                                num_pols
                            });

            /*
             * The Zarr array has its own strided_view() overload.
             *
             * Explicitly construct xstrided_slice_vector so that
             * the zarray-specific overload is selected instead of
             * the generic xtensor strided_view().
             */

            xt::xstrided_slice_vector slices{
                xt::range(
                        start_time + t,
                        start_time + t + 1),

                xt::all(),

                xt::range(
                        start_channel + c,
                        start_channel + c + 1),

                xt::all()
            };

            xt::zarray target =
                    xt::strided_view(
                            array,
                            slices);

            /*
             * Write the [1][baseline][1][pol] chunk into Zarr.
             */

            target = complex_view;
        }
    }
}


template <typename T>
static void write_uvw_component(
        xt::zarray& array,
        const T* data,
        std::size_t start_time,
        std::size_t num_times,
        std::size_t num_baselines,
        std::size_t uvw_index)
{
    auto source = xt::adapt(
            data,
            num_times * num_baselines,
            xt::no_ownership(),
            std::vector<std::size_t>{
                num_times,
                num_baselines
            });

    for (std::size_t t = 0; t < num_times; ++t)
    {
        std::vector<double> temp_data(num_baselines);

        for (std::size_t b = 0; b < num_baselines; ++b)
        {
            temp_data[b] = source(t,b);
        }

        auto temp =
                xt::adapt(
                    temp_data,
                    std::vector<std::size_t>{
                        1,
                        num_baselines,
                        1
                    });

        xt::xstrided_slice_vector slices{
            xt::range(start_time+t,start_time+t+1),
            xt::all(),
            xt::range(uvw_index,uvw_index+1)
        };

        xt::zarray target =
                xt::strided_view(array,slices);

        target = temp;
    }
}


extern "C"
void oskar_vis_block_write_zarr(
        const oskar_VisBlock* block,
        const oskar_VisHeader* header,
        oskar_Zarr* zarr,
        int block_index,
        int* status)
{
    (void) header;
    (void) block_index;

    if (*status) return;

    //fprintf(stderr, "[ZARR DEBUG] calling zarray_impl_register::init()\n");
    xt::zarray_impl_register::init();

    /*
     * Get OSKAR visibility data.
     */

    const oskar_Mem* xcorr =
            oskar_vis_block_cross_correlations_const(block);


    /*
     * Get OSKAR UVW data.
     */

    const oskar_Mem* uu =
            oskar_vis_block_baseline_uu_metres_const(block);

    const oskar_Mem* vv =
            oskar_vis_block_baseline_vv_metres_const(block);

    const oskar_Mem* ww =
            oskar_vis_block_baseline_ww_metres_const(block);


    /*
     * Block dimensions.
     */

    const std::size_t num_times =
            oskar_vis_block_num_times(block);

    const std::size_t num_channels =
            oskar_vis_block_num_channels(block);

    const std::size_t num_baselines =
            oskar_vis_block_num_baselines(block);

    const std::size_t num_pols =
            oskar_vis_block_num_pols(block);


    /*
     * Global offsets.
     */

    const std::size_t start_time =
            oskar_vis_block_start_time_index(block);

    const std::size_t start_channel =
            oskar_vis_block_start_channel_index(block);


    /*
     * ------------------------------------------------------------
     * VISIBILITY
     * ------------------------------------------------------------
     */

    if (oskar_vis_block_has_cross_correlations(block))
    {
        const void* data =
                oskar_mem_void_const(xcorr);

        const int precision =
                oskar_mem_precision(xcorr);

        if (precision == OSKAR_DOUBLE)
        {
            write_visibility_data(
                    zarr->visibility,
                    static_cast<const double*>(data),
                    start_time,
                    start_channel,
                    num_times,
                    num_channels,
                    num_baselines,
                    num_pols);
        }
        else if (precision == OSKAR_SINGLE)
        {
            write_visibility_data(
                    zarr->visibility,
                    static_cast<const float*>(data),
                    start_time,
                    start_channel,
                    num_times,
                    num_channels,
                    num_baselines,
                    num_pols);
        }
        else
        {
            *status = OSKAR_ERR_BAD_DATA_TYPE;
            return;
        }
    }


    /*
     * ------------------------------------------------------------
     * UVW
     * ------------------------------------------------------------
     */

    if (uu && vv && ww && oskar_mem_length(uu) > 0)
    {
        const int precision =
                oskar_mem_precision(uu);

        const void* u =
                oskar_mem_void_const(uu);

        const void* v =
                oskar_mem_void_const(vv);

        const void* w =
                oskar_mem_void_const(ww);

        if (precision == OSKAR_DOUBLE)
        {
            write_uvw_component(
                    zarr->uvw,
                    static_cast<const double*>(u),
                    start_time,
                    num_times,
                    num_baselines,
                    0);

            write_uvw_component(
                    zarr->uvw,
                    static_cast<const double*>(v),
                    start_time,
                    num_times,
                    num_baselines,
                    1);

            write_uvw_component(
                    zarr->uvw,
                    static_cast<const double*>(w),
                    start_time,
                    num_times,
                    num_baselines,
                    2);
        }
        else if (precision == OSKAR_SINGLE)
        {
            write_uvw_component(
                    zarr->uvw,
                    static_cast<const float*>(u),
                    start_time,
                    num_times,
                    num_baselines,
                    0);

            write_uvw_component(
                    zarr->uvw,
                    static_cast<const float*>(v),
                    start_time,
                    num_times,
                    num_baselines,
                    1);

            write_uvw_component(
                    zarr->uvw,
                    static_cast<const float*>(w),
                    start_time,
                    num_times,
                    num_baselines,
                    2);
        }
        else
        {
            *status = OSKAR_ERR_BAD_DATA_TYPE;
            return;
        }
    }
}

