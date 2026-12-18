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
