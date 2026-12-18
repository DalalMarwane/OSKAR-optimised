#!/usr/bin/env bash
#SBATCH --job-name=oskar_sweep
#SBATCH --partition=h100
#SBATCH --constraint=h100
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=16
#SBATCH --gres=gpu:1
#SBATCH --hint=nomultithread
#SBATCH --time=02:00:00
#SBATCH --output=oskar_sweep_%j.out
set -euo pipefail
module purge
module load arch/h100 gcc/13.3.0 cuda/12.8.0 cmake/3.31.4 python/3.10.4
: "${REPRO_DIR:?}" "${SCRATCH:?}"
srun --ntasks=1 python -u "$REPRO_DIR/run_sweep.py" "$@" --runner "$REPRO_DIR/run_native.sh" --output "$SCRATCH/oskar_sweep/$SLURM_JOB_ID"
