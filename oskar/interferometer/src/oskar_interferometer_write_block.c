/*
 * Copyright (c) 2011-2021, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

#include <stdio.h>
#include "interferometer/private_interferometer.h"
#include "interferometer/oskar_interferometer.h"
#include "vis/oskar_vis_block_write_ms.h"
#include "vis/oskar_vis_header_write_ms.h"
#include "vis/oskar_vis_zarr.h"

#ifdef __cplusplus
extern "C" {
#endif

void oskar_interferometer_write_block(oskar_Interferometer* h,
        const oskar_VisBlock* block, int block_index, int* status)
{
    if (*status) return;
    oskar_timer_resume(h->tmr_write);
#ifndef OSKAR_NO_MS
    if (h->ms_name && !h->ms)
    {
        h->ms = oskar_vis_header_write_ms(h->header, h->ms_name,
                h->force_polarised_ms, status);
    }
    if (h->ms) oskar_vis_block_write_ms(block, h->header, h->ms, status);
#endif
    if (h->vis_name && !h->vis)
    {
        h->vis = oskar_vis_header_write(h->header, h->vis_name, status);
    }
    if (h->vis) oskar_vis_block_write(block, h->vis, block_index, status);


#ifndef OSKAR_NO_ZARR
    if (h->zarr_name && !h->zarr)
    {
//    fprintf(stderr, "[ZARR DEBUG] Creating Zarr output: %s\n",
//                h->zarr_name);

    h->zarr = oskar_vis_header_write_zarr(
                h->header,
                h->zarr_name,
                status);
//    fprintf(stderr, "[ZARR DEBUG] oskar_vis_header_write_zarr returned: %p, status=%d\n",
//                (void*) h->zarr, *status);
    }

    if (h->zarr)
    {
//	fprintf(stderr,
//                "[ZARR DEBUG] Writing Zarr block: block_index=%d\n",
//                block_index);
        oskar_vis_block_write_zarr(
                block,
                h->header,
                h->zarr,
                block_index,
                status);
//	fprintf(stderr,
//                "[ZARR DEBUG] Finished Zarr block: block_index=%d, status=%d\n",
//                block_index, *status);
    }
#endif

    oskar_timer_pause(h->tmr_write);
}

#ifdef __cplusplus
}
#endif
