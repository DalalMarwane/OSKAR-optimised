# GPU-aware inter-node visibility transfer (DALIA)

The implemented transfer uses Open MPI, not MVAPICH2. The recovered development launch
used the DALIA module `nvhpc-hpcx-cuda13-openmpi5/26.5`, with a sender at MPI rank 0
and a receiver at rank 1 on separate GPU-equipped nodes. The OSKAR build must have
the GPU-aware MPI transfer feature enabled (`OSKAR_ENABLE_MPI_TRANSFER`).

The exact transfer-only receiver source and final transport settings are not yet recovered.
The code below is a launch template, not a verified reproduction of the paper experiment.
Provide the receiver from the original transfer experiment; do not substitute a differently
tagged or differently typed receiver.

```bash
# Inside a two-node allocation with one GPU-equipped task per node.
module purge
module load nvhpc-hpcx-cuda13-openmpi5/26.5
# Set the exact sender/receiver builds and absolute input paths.
export OSKAR_MPI_TRANSFER=1
mpirun --map-by ppr:1:node -x PATH -x LD_LIBRARY_PATH \
    -x OSKAR_MPI_TRANSFER -x SKY_MODEL -x TELESCOPE_MODEL \
    -np 1 "$SENDER_PYTHON" "$SENDER_SCRIPT" 8 2 8 2 250000 \
    : -np 1 "$RECEIVER"
```

Check that Open MPI is CUDA-aware and the sender and receiver use compatible
MPI libraries, message tags, types, sizes and termination semantics. Record the
actual MPI version, environment, transport and rank/GPU mapping. CUDA-aware
pointer support alone does not demonstrate GPUDirect RDMA. The paper studies
blocking device-buffer transfer and does not demonstrate an overlapped
calibration pipeline; the earlier KillMS development launcher was intentionally
not included as a reproduction of this measurement.
