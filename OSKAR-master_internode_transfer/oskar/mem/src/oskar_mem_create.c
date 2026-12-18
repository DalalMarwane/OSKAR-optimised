/*
 * Copyright (c) 2013-2026, The OSKAR Developers.
 * See the LICENSE file at the top-level directory of this distribution.
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>  /* Added for fprintf(). */

#ifdef OSKAR_HAVE_CUDA
#include <cuda_runtime_api.h>
#endif

#include "mem/oskar_mem.h"
#include "mem/private_mem.h"
#include "utility/oskar_device.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#ifdef __cplusplus
extern "C" {
#endif


oskar_Mem* oskar_mem_create(
        int type,
        int location,
        size_t num_elements,
        int* status
)
{
    oskar_Mem* mem = (oskar_Mem*) calloc(1, sizeof(oskar_Mem));
    if (!mem)
    {
        *status = OSKAR_ERR_MEMORY_ALLOC_FAILURE;
        return 0;
    }

    /* Initialise meta-data. */
    mem->type = type;
    mem->location = location;
    mem->num_elements = 0;
    mem->owner = 1;
    mem->data = NULL;
    mem->ref_count = 1;
    mem->mutex = oskar_mutex_create();

    /*
     * DEBUG: Print every oskar_mem_create() call.
     */

    /* Check if allocation should happen or not. */
 
    //fprintf(stderr, "STATUS oskar_Mem* is : %d \n", *status);

    if (!status || *status || num_elements == 0)
    {

   	/*fprintf(stderr,
                "[OSKAR MEM CREATE] No allocation performed "
                "(num_elements=%zu or status error)\n",
                num_elements);*/
        return mem;
    }
   

    /* Get the memory size. */
    const size_t element_size = oskar_mem_element_size(type);
    if (element_size == 0)
    {
        *status = OSKAR_ERR_BAD_DATA_TYPE;
        return mem;
    }

    const size_t bytes = num_elements * element_size;


    /* Check whether the memory should be on the host or the device. */
    mem->num_elements = num_elements;

    /*
     * ============================================================
     * NORMAL CPU MEMORY
     * ============================================================
     */
    if (location == OSKAR_CPU)
    {
        /*fprintf(stderr,
                "[OSKAR MEM CREATE] --> ALLOCATING NORMAL CPU MEMORY\n");*/

        /* Allocate host memory, suitably aligned to the element size. */
#ifdef OSKAR_OS_WIN

        mem->data = _aligned_malloc(bytes, element_size);
        if (mem->data) memset(mem->data, 0, bytes);

#elif defined(OSKAR_OS_MAC) || _POSIX_C_SOURCE >= 200112L

        const size_t alignment = MAX(element_size, 16);
        const int error = posix_memalign(
                &mem->data, alignment, bytes);

        if (error != 0)
        {
            *status = OSKAR_ERR_MEMORY_ALLOC_FAILURE;
            return mem;
        }
        else if (mem->data)
        {
            memset(mem->data, 0, bytes);
        }

#else

        mem->data = calloc(num_elements, element_size);

#endif

        if (mem->data == NULL)
        {
            *status = OSKAR_ERR_MEMORY_ALLOC_FAILURE;
            return mem;
        }

        /*fprintf(stderr,
                "[OSKAR MEM CREATE] CPU allocation successful: "
                "ptr=%p, bytes=%zu\n",
                mem->data, bytes);*/
    }

    /*
     * ============================================================
     * PINNED CPU MEMORY
     * ============================================================
     */
    else if (location == OSKAR_CPU_PINNED)
    {
        /*fprintf(stderr,
                "[OSKAR MEM CREATE] --> ALLOCATING PINNED CPU MEMORY\n");*/

#ifdef OSKAR_HAVE_CUDA

        *status = (int) cudaMallocHost(&mem->data, bytes);

        if (!*status && mem->data == NULL)
        {
            *status = OSKAR_ERR_MEMORY_ALLOC_FAILURE;
        }
        else if (!*status)
        {
            memset(mem->data, 0, bytes);

             /*fprintf(stderr,
                    "[OSKAR MEM CREATE] PINNED allocation successful: "
                    "ptr=%p, bytes=%zu\n",
                    mem->data, bytes);*/
        }
        else
        {
            /*fprintf(stderr,
                    "[OSKAR MEM CREATE] PINNED allocation FAILED: "
                    "CUDA error=%d\n",
                    *status);*/
        }

#else

        /*fprintf(stderr,
                "[OSKAR MEM CREATE] ERROR: CUDA not available for "
                "pinned allocation\n");*/

        *status = OSKAR_ERR_CUDA_NOT_AVAILABLE;

#endif
    }

    /*
     * ============================================================
     * GPU MEMORY
     * ============================================================
     */
    else if (location == OSKAR_GPU)
    {
        /*fprintf(stderr,
                "[OSKAR MEM CREATE] --> ALLOCATING GPU MEMORY\n");*/

#ifdef OSKAR_HAVE_CUDA

        /* Allocate GPU memory. For efficiency, don't clear it. */
        *status = (int) cudaMalloc(&mem->data, bytes);

        if (!*status && mem->data == NULL)
        {
            *status = OSKAR_ERR_MEMORY_ALLOC_FAILURE;
        }

        if (!*status)
        {
            /*fprintf(stderr,
                    "[OSKAR MEM CREATE] GPU allocation successful: "
                    "ptr=%p, bytes=%zu\n",
                    mem->data, bytes);*/
        }
        else
        {
            /*fprintf(stderr,
                    "[OSKAR MEM CREATE] GPU allocation FAILED: "
                    "CUDA error=%d\n",
                    *status);*/
        }

#else

        /*fprintf(stderr,
                "[OSKAR MEM CREATE] ERROR: CUDA not available\n");*/

        *status = OSKAR_ERR_CUDA_NOT_AVAILABLE;

#endif
    }

    /*
     * ============================================================
     * OPENCL MEMORY
     * ============================================================
     */
    else if (location == OSKAR_CL)
    {
        /*fprintf(stderr,
                "[OSKAR MEM CREATE] --> ALLOCATING OPENCL MEMORY\n");*/

#ifdef OSKAR_HAVE_OPENCL

        cl_int error = 0;

        mem->buffer = clCreateBuffer(
                oskar_device_context_cl(),
                CL_MEM_READ_WRITE,
                bytes,
                NULL,
                &error
        );

        if (error != CL_SUCCESS)
        {
            *status = OSKAR_ERR_MEMORY_ALLOC_FAILURE;
        }

        mem->data = (void*) (mem->buffer);

#else

        fprintf(stderr,
                "[OSKAR MEM CREATE] ERROR: OpenCL not available\n");

        *status = OSKAR_ERR_OPENCL_NOT_AVAILABLE;

#endif
    }

    /*
     * ============================================================
     * INVALID LOCATION
     * ============================================================
     */
    else
    {
        fprintf(stderr,
                "[OSKAR MEM CREATE] ERROR: INVALID LOCATION = %d\n",
                location);

        *status = OSKAR_ERR_BAD_LOCATION;
    }

    /* Return a handle to the structure. */
    return mem;
}

#ifdef __cplusplus
}
#endif
