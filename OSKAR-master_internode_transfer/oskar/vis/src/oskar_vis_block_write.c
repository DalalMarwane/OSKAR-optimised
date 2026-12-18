/*
 * Copyright (c) 2015-2020, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

#include "vis/private_vis_block.h"
#include "vis/oskar_vis_block.h"
#include "binary/oskar_binary.h"
#include "mem/oskar_binary_write_mem.h"


#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h> /* Included for fprintf */

void oskar_vis_block_write(const oskar_VisBlock* vis, oskar_Binary* h,
        int block_index, int* status)
{
    fprintf(stderr, "[WRITE START] Block index: %d, Initial status: %d\n", 
            block_index, *status);

    if (*status) {
        fprintf(stderr, "[WRITE ABORTED] Skipping write because status was already non-zero (%d)\n", *status);
        return;
    }

    /* Inspect dimension metadata */
    if (vis->dim_start_size) {
        fprintf(stderr, "[WRITE INFO] Dimensions for Block %d:\n"
                "  - Time range: %d to %d\n"
                "  - Chan range: %d to %d\n"
                "  - Num times:  %d, Num chans: %d, Num baselines: %d\n",
                block_index,
                vis->dim_start_size[0], vis->dim_start_size[0] + vis->dim_start_size[2] - 1,
                vis->dim_start_size[1],  vis->dim_start_size[1] + vis->dim_start_size[3] - 1,
                vis->dim_start_size[2], vis->dim_start_size[3], vis->dim_start_size[4]);
    } else {
        fprintf(stderr, "[WRITE ERROR] vis->dim_start_size is NULL!\n");
    }

    /* Write visibility metadata. */
    oskar_binary_write(h, OSKAR_INT,
            OSKAR_TAG_GROUP_VIS_BLOCK,
            OSKAR_VIS_BLOCK_TAG_DIM_START_AND_SIZE, block_index,
            sizeof(int) * 6, vis->dim_start_size, status);
    fprintf(stderr, "[WRITE STEP] Written metadata. Status: %d\n", *status);

    /* Write the auto-correlation data. */
    if (oskar_vis_block_has_auto_correlations(vis))
    {
        fprintf(stderr, "[WRITE AUTO] Block %d has auto-correlations. Ptr: %p\n", 
                block_index, (void*)vis->auto_correlations);
        oskar_binary_write_mem(h, vis->auto_correlations,
                OSKAR_TAG_GROUP_VIS_BLOCK,
                OSKAR_VIS_BLOCK_TAG_AUTO_CORRELATIONS, block_index, 0, status);
        fprintf(stderr, "[WRITE STEP] Written auto-correlations. Status: %d\n", *status);
    }
    else
    {
        fprintf(stderr, "[WRITE AUTO] Block %d has NO auto-correlations.\n", block_index);
    }

    /* Write the cross-correlation data. */
    if (oskar_vis_block_has_cross_correlations(vis))
    {
        fprintf(stderr, "[WRITE CROSS] Block %d has cross-correlations. Ptr: %p\n", 
                block_index, (void*)vis->cross_correlations);


// Cross_correlations mem check*****
//**********************************
    size_t mem_len = oskar_mem_length(vis->cross_correlations);
    int mem_type   = oskar_mem_type(vis->cross_correlations);
    int is_matrix  = oskar_type_is_matrix(mem_type);
    int is_complex = oskar_type_is_complex(mem_type);
    int is_double  = oskar_type_is_double(mem_type);
    
    /* Calculate expected elements based on dimensions parsed in INFO */
    int num_times     = vis->dim_start_size[2];
    int num_chans     = vis->dim_start_size[3];
    int num_baselines = vis->dim_start_size[4];
    int num_pols      = is_matrix ? 4 : 1;
    long long expected_elements = (long long)num_times * num_chans * num_baselines * num_pols;

    fprintf(stderr, "[DIAGNOSTIC BLOCK 0]\n"
            "  - Pointer: %p\n"
            "  - Memory Location: %d (0=CPU, 1=GPU)\n"
            "  - Matrix?: %s, Complex?: %s, Double Precision?: %s\n"
            "  - Actual Memory Array Length: %lld elements\n"
            "  - Header Expected Length:     %lld elements\n",
            (void*)vis->cross_correlations,
            oskar_mem_location(vis->cross_correlations),
            is_matrix ? "YES" : "NO", is_complex ? "YES" : "NO", is_double ? "YES" : "NO",
            (long long)mem_len,
            expected_elements);

    if ((long long)mem_len != expected_elements) {
        fprintf(stderr, "[CRITICAL WARNING] SIZE MISMATCH! The actual memory size (%lld) "
                "does not match the expected size from the header dimensions (%lld)!\n",
                (long long)mem_len, expected_elements);
    }

//************************
//************************


        oskar_binary_write_mem(h, vis->cross_correlations,
                OSKAR_TAG_GROUP_VIS_BLOCK,
                OSKAR_VIS_BLOCK_TAG_CROSS_CORRELATIONS, block_index, 0, status);
        fprintf(stderr, "[WRITE STEP] Written cross-correlations. Status: %d\n", *status);

        /* Write the station coordinate data. */
        if (oskar_mem_length(vis->station_uvw_metres[0]) > 0)
        {
            fprintf(stderr, "[WRITE COORDS] Station-level coordinates active.\n"
                    "  - U-length: %d (ptr: %p)\n"
                    "  - V-length: %d (ptr: %p)\n"
                    "  - W-length: %d (ptr: %p)\n",
                    (int)oskar_mem_length(vis->station_uvw_metres[0]), (void*)vis->station_uvw_metres[0],
                    (int)oskar_mem_length(vis->station_uvw_metres[1]), (void*)vis->station_uvw_metres[1],
                    (int)oskar_mem_length(vis->station_uvw_metres[2]), (void*)vis->station_uvw_metres[2]);

            oskar_binary_write_mem(h, vis->station_uvw_metres[0],
                    OSKAR_TAG_GROUP_VIS_BLOCK,
                    OSKAR_VIS_BLOCK_TAG_STATION_U, block_index, 0, status);
            oskar_binary_write_mem(h, vis->station_uvw_metres[1],
                    OSKAR_TAG_GROUP_VIS_BLOCK,
                    OSKAR_VIS_BLOCK_TAG_STATION_V, block_index, 0, status);
            oskar_binary_write_mem(h, vis->station_uvw_metres[2],
                    OSKAR_TAG_GROUP_VIS_BLOCK,
                    OSKAR_VIS_BLOCK_TAG_STATION_W, block_index, 0, status);
            fprintf(stderr, "[WRITE STEP] Written station coordinates. Status: %d\n", *status);
        }
        else if (oskar_mem_length(vis->baseline_uvw_metres[0]) > 0)
        {
            fprintf(stderr, "[WRITE COORDS] Baseline-level coordinates active.\n"
                    "  - UU-length: %d (ptr: %p)\n"
                    "  - VV-length: %d (ptr: %p)\n"
                    "  - WW-length: %d (ptr: %p)\n",
                    (int)oskar_mem_length(vis->baseline_uvw_metres[0]), (void*)vis->baseline_uvw_metres[0],
                    (int)oskar_mem_length(vis->baseline_uvw_metres[1]), (void*)vis->baseline_uvw_metres[1],
                    (int)oskar_mem_length(vis->baseline_uvw_metres[2]), (void*)vis->baseline_uvw_metres[2]);

            oskar_binary_write_mem(h, vis->baseline_uvw_metres[0],
                    OSKAR_TAG_GROUP_VIS_BLOCK,
                    OSKAR_VIS_BLOCK_TAG_BASELINE_UU, block_index, 0, status);
            oskar_binary_write_mem(h, vis->baseline_uvw_metres[1],
                    OSKAR_TAG_GROUP_VIS_BLOCK,
                    OSKAR_VIS_BLOCK_TAG_BASELINE_VV, block_index, 0, status);
            oskar_binary_write_mem(h, vis->baseline_uvw_metres[2],
                    OSKAR_TAG_GROUP_VIS_BLOCK,
                    OSKAR_VIS_BLOCK_TAG_BASELINE_WW, block_index, 0, status);
            fprintf(stderr, "[WRITE STEP] Written baseline coordinates. Status: %d\n", *status);
        }
        else
        {
            fprintf(stderr, "[WRITE COORDS WARNING] Block %d has cross-correlations but coordinate arrays are empty!\n", block_index);
        }
    }
    else
    {
        fprintf(stderr, "[WRITE CROSS] Block %d has NO cross-correlations.\n", block_index);
    }

    fprintf(stderr, "[WRITE END] Completed Block index: %d, Exit status: %d\n\n", 
            block_index, *status);
}


#ifdef __cplusplus
}
#endif
