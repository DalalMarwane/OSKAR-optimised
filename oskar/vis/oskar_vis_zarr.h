/*
 * Copyright (c) 2026, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

#ifndef OSKAR_VIS_ZARR_H_
#define OSKAR_VIS_ZARR_H_

#ifdef __cplusplus
extern "C" {
#endif

struct oskar_VisBlock;
struct oskar_VisHeader;

typedef struct oskar_Zarr oskar_Zarr;

/* Create the Zarr output and its arrays. */
oskar_Zarr* oskar_vis_header_write_zarr(
        const struct oskar_VisHeader* header,
        const char* filename,
        int* status);

/* Write one visibility block. */
void oskar_vis_block_write_zarr(
        const struct oskar_VisBlock* block,
        const struct oskar_VisHeader* header,
        oskar_Zarr* zarr,
        int block_index,
        int* status);

/* Free the Zarr writer. */
void oskar_vis_zarr_free(oskar_Zarr* zarr);

#ifdef __cplusplus
}
#endif

#endif
