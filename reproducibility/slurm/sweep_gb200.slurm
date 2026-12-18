#!/usr/bin/env bash
#SBATCH --job-name=oskar_sweep
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=10
#SBATCH --gres=gpu:1
#SBATCH --time=06:00:00
#SBATCH --output=oskar_sweep_%j.out
set -euo pipefail
module purge
module load nvhpc
: "${REPRO_DIR:?}" "${WORK:?}"
srun --ntasks=1 python3 -u "$REPRO_DIR/run_sweep.py" "$@" --runner "$REPRO_DIR/run_container.sh" --output "$WORK/oskar_sweep/$SLURM_JOB_ID"
