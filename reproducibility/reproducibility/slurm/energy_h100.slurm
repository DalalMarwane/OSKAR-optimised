#!/bin/bash
#SBATCH --job-name=oskar_energy_h100
#SBATCH --partition=h100
#SBATCH --constraint=h100
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=16
#SBATCH --gres=gpu:1
#SBATCH --time=02:00:00
#SBATCH --hint=nomultithread
#SBATCH --output=oskar_energy_h100_%j.out
#SBATCH --error=oskar_energy_h100_%j.err

set -e
set -o pipefail

module purge

# Remove old OSKAR paths inherited from the submission shell.
clean_oskar_paths() {
    local value="$1" entry result=""
    local -a entries
    IFS=: read -r -a entries <<< "$value"
    for entry in "${entries[@]}"; do
        [[ -n "$entry" ]] || continue
        case "$entry" in
            "$SCRATCH"/environments/oskar_h100/*|\
            "$SCRATCH"/environments/oskar_h100_optimised/*|\
            "$SCRATCH"/installations/oskar_h100/*|\
            "$SCRATCH"/installations/oskar_h100_optimised/*) continue ;;
        esac
        result="${result:+$result:}$entry"
    done
    printf '%s' "$result"
}

export PATH="$(clean_oskar_paths "$PATH")"
export LD_LIBRARY_PATH="$(clean_oskar_paths "${LD_LIBRARY_PATH:-}")"
unset VIRTUAL_ENV VIRTUAL_ENV_PROMPT PYTHONPATH PYTHONHOME
unset OSKAR_DIR OSKAR_SRC OSKAR_LIB_DIR OSKAR_INC_DIR CUDA_HOME
hash -r

# Same software stack for both builds.
module load arch/h100
module load gcc/13.3.0
module load cuda/12.8.0
module load cmake/3.31.4
module load python/3.10.4

export CUDA_HOME="$(dirname "$(dirname "$(command -v nvcc)")")"
export PATH="$CUDA_HOME/bin:$PATH"
export LD_LIBRARY_PATH="$CUDA_HOME/lib64:$CUDA_HOME/targets/x86_64-linux/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export PYTHONNOUSERSITE=1

# Driver uses the original venv. It never imports OSKAR itself.
# The benchmark launches each simulation with its own interpreter and libraries.
DRIVER="$SCRATCH/environments/oskar_h100/bin/python"
: "${REPRO_DIR:?Set REPRO_DIR to the absolute reproducibility directory}"
: "${SKY_MODEL:?Set the absolute sky-model path}"
: "${TELESCOPE_MODEL:?Set the absolute telescope-model directory}"
export PYTHON_SCRIPT="${PYTHON_SCRIPT:-$REPRO_DIR/simulate.py}"
BENCHMARK_SCRIPT="$REPRO_DIR/energy/benchmark_energy_h100.py"
PLOT_SCRIPT="$REPRO_DIR/energy/plot_energy.py"

# All benchmark outputs and temp files stay in scratch.
export OUTDIR="${OUTDIR:-$SCRATCH/energy_results/$SLURM_JOB_ID}"
export TMPDIR="${TMPDIR:-$SCRATCH/oskar_energy_tmp/$SLURM_JOB_ID}"
mkdir -p "$OUTDIR" "$TMPDIR"

# Override any of these from the login node before sbatch.
export SIZES="${SIZES:-64}"
export REPS="${REPS:-1}"
export CHUNK="${CHUNK:-100000}"
export SAMPLE_INTERVAL="${SAMPLE_INTERVAL:-1}"
export COOLDOWN="${COOLDOWN:-15}"

export MPLBACKEND=Agg
export MPLCONFIGDIR="$OUTDIR/.matplotlib"

cd "$SCRATCH"

echo "Job ID: $SLURM_JOB_ID"
echo "Hostname: $(hostname)"
echo "CUDA_VISIBLE_DEVICES=${CUDA_VISIBLE_DEVICES:-unknown}"
echo "SLURM_JOB_GPUS=${SLURM_JOB_GPUS:-unknown}"
echo "Sizes=$SIZES | Reps=$REPS | Chunk=$CHUNK"
echo "Sample interval=$SAMPLE_INTERVAL s | Cooldown=$COOLDOWN s"
echo "Simulation: $PYTHON_SCRIPT"
echo "Driver: $DRIVER"
echo "Results: $OUTDIR"

module list 2>&1 | tee "$OUTDIR/modules.txt"
nvidia-smi
nvidia-smi -q -d CLOCK
nvidia-smi -q > "$OUTDIR/gpu_configuration.txt"

# No forced GPU clock setting: Jean Zay reported control_disabled earlier.
# Actual SM/memory clocks and GPU temperature are sampled for each simulation.
"$DRIVER" -c "import pynvml, matplotlib; print('NVML and Matplotlib available')"

# Same allocated physical GPU, two sequential native OSKAR versions.
srun --ntasks=1 "$DRIVER" -u "$BENCHMARK_SCRIPT" 2>&1 | tee "$OUTDIR/benchmark.log"

# Plot automatically after successful benchmarks.
"$DRIVER" "$PLOT_SCRIPT" "$OUTDIR"

echo "Benchmark completed. Results and figures: $OUTDIR"
