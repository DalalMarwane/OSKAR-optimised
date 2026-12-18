#!/usr/bin/env bash
#SBATCH --job-name=oskar_energy
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=10
#SBATCH --gres=gpu:1
#SBATCH --time=06:00:00
#SBATCH --output=oskar_energy_%j.out
set -euo pipefail
module purge
module load nvhpc
: "${REPRO_DIR:?}" "${WORK:?}" "${SIF_ORIGINAL:?}" "${SIF_OPTIMISED:?}" "${SKY_MODEL:?}" "${TELESCOPE_MODEL:?}"
export PYTHON_SCRIPT="${PYTHON_SCRIPT:-$REPRO_DIR/simulate.py}"
export OUTDIR="${OUTDIR:-$WORK/energy_results/$SLURM_JOB_ID}"
export TMPDIR="${TMPDIR:-$WORK/energy_tmp/$SLURM_JOB_ID}"
export SIZES="${SIZES:-64}" REPS="${REPS:-1}" CHUNK="${CHUNK:-100000}"
export SAMPLE_INTERVAL="${SAMPLE_INTERVAL:-0.1}" COOLDOWN="${COOLDOWN:-15}" MPLBACKEND=Agg
mkdir -p "$OUTDIR" "$TMPDIR"
module list > "$OUTDIR/modules.txt" 2>&1
nvidia-smi -q > "$OUTDIR/gpu_configuration.txt"
srun --ntasks=1 "${BENCH_PYTHON:-python3}" -u "$REPRO_DIR/energy/benchmark_energy_gb200.py" | tee "$OUTDIR/benchmark.log"
"${BENCH_PYTHON:-python3}" "$REPRO_DIR/energy/plot_energy.py" "$OUTDIR"
