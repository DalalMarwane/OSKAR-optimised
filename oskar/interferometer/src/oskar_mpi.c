#ifndef OSKAR_MPI_H_
#define OSKAR_MPI_H_

#include <mpi.h>

typedef struct {
    MPI_Comm comm;
    int rank;
    int world_size;
} OskarMpi;

int oskar_mpi_init(OskarMpi* ctx, MPI_Comm comm);

#endif
[urn69rk@jean-zay2: interferometer]$ cat src/oskar_mpi.c
#include "oskar_mpi.h"

int oskar_mpi_init(OskarMpi* ctx, MPI_Comm comm)
{
    ctx->comm = comm;

    MPI_Comm_rank(comm, &ctx->rank);
    MPI_Comm_size(comm, &ctx->world_size);

    return ctx->world_size == 2 ? 0 : -1;
}
