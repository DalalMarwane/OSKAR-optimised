# OSKAR-HPC: experiment reproducibility

This directory is a compact **draft reproducibility artifact** accompanying the
OSKAR-HPC paper. It recovers benchmark routines and available measured results
and provides portable adaptations of the experiment launchers. The OSKAR
source and upstream licence are at the repository root.

## Status and provenance

| Component | Status |
|---|---|
| H100 energy benchmark and plotting | Recovered December 15 scripts; paths sanitised |
| GB200 energy benchmark | Recovered December 15 NVML code; CUDA-to-NVML PCI mapping, portable bindings |
| Simulation driver | Adapted from recovered December 11 SettingsTree script |
| Stream, chunk and I/O sweeps | Reconstructed from experiment method and logs |
| Nsight commands and roofline | Recovered profiling commands and roofline analysis; input paths configurable |
| Measurement Set checker | New implementation of the validation procedure |
| Data | Available timings extracted from original logs; three paper tables transcribed separately |
| MPI | Documented launch template; exact receiver and transport configuration still needed |

**Before tagging a scientific release:** verify the exact original and optimised
commits, builds, dependency versions, stream environment variable names,
source counts and output format for every experiment. Supply the telescope
model, original sky models (or a documented way to obtain them), and remaining
raw benchmark data and receiver code. These scripts have not been exercised
on the original GPUs in this packaging workflow. The reference simulation was
a 1,692,539-source model; the stream experiment used separate models containing
100,000, 500,000, and 1,000,000 sources. These are not interchangeable with
the maximum number of sources per chunk. Do not claim exact reproduction with
different sky data or baseline revisions.

## Platforms and prerequisites

- Jean Zay: NVIDIA H100, GCC 13.3.0, CUDA 12.8.0, CMake 3.31.4, Python 3.10.4.
  Original and optimised installations in
  `$SCRATCH/installations/{oskar_h100,oskar_h100_optimised}` with corresponding
  virtual environments under `$SCRATCH/environments/`.
- DALIA: NVIDIA GB200 NVL72, ARM64, Apptainer GPU-enabled images for the baseline
  and optimised builds. The MPI development environment used Open MPI 5 in
  NVIDIA HPC SDK 26.5 (CUDA 13.2).
- Follow the root OSKAR build instructions. Record exact source commits and
  configuration commands, including GPU architecture, floating-point precision,
  MPI and output-format support; use separate baseline and optimised installs.
- Install `requirements.txt` in the benchmark/plotting interpreter; OSKAR bindings
  must be built in their respective native environments or containers.
- Profiling requires Nsight Systems and Nsight Compute. For the roofline
  script use the NVIDIA-supplied `ncu_report` module with compatible reports.
- Supply a site-authorised Slurm account at submission rather than embedding
  one in these files.

## 1. Set input paths

From the repository root:

```bash
export REPRO_DIR="$(realpath reproducibility)"
export SKY_MODEL=/absolute/path/to/sky.osm
export TELESCOPE_MODEL=/absolute/path/to/SKA-LOW-AAstar.ska-ost-array-config-2.3.1.tm
export OUTPUT_FORMAT=ms
```

Set these to the original input models for the relevant experiment. The
recovered driver uses FP32, 50 MHz start, 3 MHz channel spacing, RA 20 deg,
Dec -30 deg, 2000-01-01 14:00 UTC, 12-hour observation length, 1 MHz channel
bandwidth and 10 s averaging. Confirm these settings for each paper experiment.
The five simulation arguments are time steps, channels, maximum time samples
per block, maximum channels per block, and maximum sources per chunk.

## 2. Application performance

Run in a clean module-only submission shell. Native runner expects the
original H100 environment directory names; container runner needs absolute
`SIF_ORIGINAL` and `SIF_OPTIMISED` paths. Do not reuse a live OSKAR environment.
On Jean Zay, images must be in an authorised location (normally SCRATCH).

First identify and verify the actual runtime selectors in the compiled source:

```bash
git grep -nE 'getenv\(.*(STREAM|LANE|PINNED)' -- oskar
```

Use the exact environment variable names supported by the tested build as
`CHANNEL_VAR` and `STATION_VAR`; no guessed names are hardcoded. Set pinned-host
memory and other tested options consistently, and check the simulation logs to
ensure the requested count was actually used.

```bash
# Set CHANNEL_VAR and STATION_VAR to the confirmed variable names.
sbatch --account=YOUR_ACCOUNT "$REPRO_DIR/slurm/sweep_h100.slurm" streams \
  --channel-var "$CHANNEL_VAR" --station-var "$STATION_VAR" \
  --sizes 8 16 32 64 --streams 2 4 8 --station-lanes 4 --reps 5 --chunk 100000

# DALIA: set the two image paths, then run separately for each fixed sky model.
sbatch "$REPRO_DIR/slurm/sweep_gb200.slurm" streams \
  --channel-var "$CHANNEL_VAR" --station-var "$STATION_VAR" \
  --sizes 8 16 32 64 --streams 2 4 8 --station-lanes 4 --reps 5 --chunk 100000
```

For chunk scaling, keep the sky and simulation size fixed:
```bash
# Set FIXED_SIZE to the actual tested time-frequency size.
sbatch --account=YOUR_ACCOUNT "$REPRO_DIR/slurm/sweep_h100.slurm" chunks \
  --sizes "$FIXED_SIZE" --reps 1 --version optimised
```
The 20 rounded logarithmically spaced chunk sizes run from 1,000 to 1,000,000.
The same sweep supports `io` to compare MSv2/Zarr using matching builds with
both output interfaces and fixed inputs. For the paper's I/O-only timing,
retain the exact original instrumentation; this reconstructed sweep measures
simulation elapsed time (including output writing), not isolated write time.
Adjust Slurm time limits and storage allocations to fit the sweep. Each execution has its own directory, log and output dataset. Results are
`runs.csv` and `summary.csv` (medians; speedup = median baseline / median optimised).

## 3. Energy and EDP

The recovered NVML routines compute joules from cumulative GPU energy
counters, with sampled power as an independent integration estimate.
Mean power is energy divided by elapsed wall time; EDP is energy times elapsed
time. This is GPU-only energy, not node-level energy. Never compare clocks
or energy measurements from different configurations without documenting them.
Peak memory and utilisation are sampled device-wide quantities.

```bash
# H100, native environments (as above).
SIZES=64 REPS=1 CHUNK=100000 SAMPLE_INTERVAL=1 COOLDOWN=15 \
  sbatch --account=YOUR_ACCOUNT "$REPRO_DIR/slurm/energy_h100.slurm"

# GB200: the allocated CUDA device is mapped to NVML via PCI bus ID.
SIZES=64 REPS=1 CHUNK=100000 SAMPLE_INTERVAL=0.1 COOLDOWN=15 \
  sbatch "$REPRO_DIR/slurm/energy_gb200.slurm"
```

GB200 also requires `WORK`, both image paths and the CUDA runtime (default
`libcudart.so.13`); the host
`BENCH_PYTHON` must have NVML and Matplotlib. The script requires one CUDA-visible GPU and accepts an optional
`GPU_UUID` for additional verification. Verify that the logged UUID belongs
to the allocation, especially on shared nodes. Do not hardcode someone else's
physical GPU or allocation. Both scripts save GPU configuration, measurement
CSVs, logs, and comparison plots in their output directory. The H100 wrapper
does not force GPU clocks (clock control was unavailable at one point);
match and report achieved clocks from measurements. The paper reports fixed
maximum operating clocks: H100 1979/2619 MHz, GB200 2060/3996 MHz (SM/memory).
Confirm the exact clock policy and sampled clocks before reproducing those
results. Defaults are recovered or proposed launch defaults, not a guarantee
that each plotted paper value used them.

Replot existing **raw** energy CSVs using
`python "$REPRO_DIR/energy/plot_energy.py" /path/to/results`.

## 4. Profiling

Within a correctly configured GPU allocation and the tested OSKAR environment,
create a fresh output directory for each command, then run:
```bash
"$REPRO_DIR/profiling/profile.sh" systems /path/to/profile \
  python "$REPRO_DIR/simulate.py" 8 8 8 8 250000
"$REPRO_DIR/profiling/profile.sh" xcorr /path/to/xcorr \
  python "$REPRO_DIR/simulate.py" 8 8 8 8 250000
python "$REPRO_DIR/profiling/roofline.py" \
  --h100 /path/to/h100.ncu-rep --gb200 /path/to/gb200.ncu-rep
```
The source-counter profiling procedure targets the dominant cross-correlation
kernel. Preserve matching executable builds, CUDA source line information and
NCU reports; report exact replay and clock control options. The recovered
roofline analysis uses the peak limits and metrics from the earlier analysis;
verify them against the final device measurements and paper.

## 5. Numerical validation and MPI

For comparable Measurement Sets with identical row ordering:
```bash
python "$REPRO_DIR/compare_ms.py" baseline.ms optimised.ms \
  --rtol YOUR_RTOL --atol YOUR_ATOL
```
Replace tolerance placeholders with the paper's validated values. The checker
compares DATA and UVW, TIME, antenna IDs and FLAG in bounded row blocks and
reports error metrics. It does not prove image equivalence or validate every
Measurement Set subtable. For MPI see [mpi/README.md](mpi/README.md).

## 6. Included results

- `results/gb200_streams8_runs.csv`: recovered logged repetitions with eight
  channel streams and four station lanes, including some 128x128 exploratory
  results. The end of the final configuration is incomplete.
- `results/h100_stream_runs.csv`: recovered one-repetition timings; the input
  log ends during the 64x64 comparison. No missing measurements were invented.
- `results/*_reported.csv`: values transcribed from the December 18 paper
  draft, NOT raw measurement files. Check against the submitted manuscript.
  These include the stream speedup table, energy table and the compute-bound
  subset of the chunk sweep.

Original raw NVML samples, the remaining stream/chunk/I/O logs, exact baseline
revision, the final MPI transfer receiver and input datasets must be added or
documented before stating that all reported results can be reproduced.
Before distributing telescope or sky models, confirm redistribution rights.
