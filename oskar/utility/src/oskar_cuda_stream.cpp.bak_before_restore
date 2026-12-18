#include "utility/oskar_cuda_stream.h"

#ifdef OSKAR_HAVE_CUDA
#include <cuda_runtime_api.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifdef OSKAR_HAVE_CUDA
namespace { 
    thread_local cudaStream_t g_current_stream = 0;
}
#endif

void* oskar_cuda_stream_create(int* status)
{
#ifdef OSKAR_HAVE_CUDA 
       cudaStream_t s = 0;
       if (!status || *status) return 0;
       const cudaError_t err = cudaStreamCreateWithFlags(&s,
cudaStreamDefault);
       if ( err != cudaSuccess)
       {
        *status = (int) err;
        return 0;
       }
       return (void*) s;
#else
    (void) status; 
    return 0;
#endif
}


void oskar_cuda_stream_destroy(void* stream)
{
#ifdef OSKAR_HAVE_CUDA
    if (stream) cudaStreamDestroy((cudaStream_t) stream);
#else
    (void) stream;
#endif
}


void oskar_cuda_stream_set_current(void* stream)
{
#ifdef OSKAR_HAVE_CUDA 
    g_current_stream = (cudaStream_t) stream;
#else
    (void) stream;
#endif
}


void* oskar_cuda_stream_get_current(void)
{
#ifdef OSKAR_HAVE_CUDA
    return (void*) g_current_stream;
#else 
    return 0;
#endif
}

void oskar_cuda_stream_synchronize(void* stream, int* status)
{
#ifdef OSKAR_HAVE_CUDA
    if (!status || *status) return;
    if (!stream) return;
    const cudaError_t err = cudaStreamSynchronize((cudaStream_t) stream);
    if (err != cudaSuccess) *status = (int) err;
#else
    (void) stream;
    (void) status;
#endif
}

#ifdef __cplusplus
}
#endif
