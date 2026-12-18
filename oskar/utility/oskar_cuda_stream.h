#ifndef OSKAR_CUDA_STREAM_H_
#define OSKAR_CUDA_STREAM_H_
#ifdef __cplusplus
extern "C" {
#endif

/* Opaque stream handle: actually cudaStream_t underneath when CUDA is
enabled. */

void* oskar_cuda_stream_create(int* status);
void oskar_cuda_stream_destroy(void* stream);
void oskar_cuda_stream_set_current(void* stream);
void* oskar_cuda_stream_get_current(void);
void oskar_cuda_stream_synchronize(void* stream, int* status);

#ifdef __cplusplus
}
#endif

#endif /* include guard */