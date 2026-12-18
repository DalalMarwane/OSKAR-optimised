import os
import csv
import time
import threading
import subprocess
import statistics
import ctypes
from pathlib import Path

import pynvml as nvml


# ============================================================
# Configuration
# ============================================================

SCRATCH = Path(os.environ["SCRATCH"]).resolve()

ORIGINAL = "oskar_h100"
OPTIMISED = "oskar_h100_optimised"
PYTHON_SCRIPT = str(Path(os.environ["PYTHON_SCRIPT"]).resolve())
OUTDIR = Path(os.environ["OUTDIR"]).resolve()
TMPDIR = Path(os.environ["TMPDIR"]).resolve()

SIZES = [int(x) for x in os.environ.get("SIZES", "64").split()]
REPS = int(os.environ.get("REPS", "1"))
CHUNK = int(os.environ.get("CHUNK", "100000"))
INTERVAL = float(os.environ.get("SAMPLE_INTERVAL", "1"))
COOLDOWN = float(os.environ.get("COOLDOWN", "15"))

if (not SIZES or len(set(SIZES)) != len(SIZES)
        or min(SIZES) <= 0 or REPS <= 0 or CHUNK <= 0
        or INTERVAL <= 0 or COOLDOWN < 0):
    raise ValueError("Invalid benchmark configuration")

OUTDIR.mkdir(parents=True, exist_ok=True)
TMPDIR.mkdir(parents=True, exist_ok=True)


# ============================================================
# Independent native OSKAR runtime environments
# ============================================================

def clean_search_path(value):
    """Remove both OSKAR prefixes from inherited search paths."""
    roots = [
        SCRATCH / parent / name
        for parent in ("environments", "installations")
        for name in (ORIGINAL, OPTIMISED)
    ]
    entries = []
    for item in value.split(os.pathsep):
        if not item:
            continue
        path = Path(item).resolve()
        if not any(path == root or root in path.parents for root in roots):
            entries.append(item)
    return entries


def native_environment(env_name):
    venv = SCRATCH / "environments" / env_name
    install = SCRATCH / "installations" / env_name
    python = venv / "bin" / "python"

    if not python.is_file() or not (install / "lib").is_dir():
        raise RuntimeError(f"Incomplete installation: {env_name}")

    env = os.environ.copy()
    env.pop("PYTHONPATH", None)
    env.pop("OSKAR_MPI_TRANSFER", None)
    env.pop("PYTHONHOME", None)
    env["PYTHONNOUSERSITE"] = "1"
    env["VIRTUAL_ENV"] = str(venv)
    env["OSKAR_DIR"] = str(install)
    env["OSKAR_LIB_DIR"] = str(install / "lib")
    env["OSKAR_INC_DIR"] = str(install / "include")
    env.pop("OSKAR_SRC", None)

    cuda = Path(env["CUDA_HOME"])
    env["PATH"] = os.pathsep.join(
        [str(venv / "bin"), str(install / "bin"), str(cuda / "bin")]
        + clean_search_path(env.get("PATH", ""))
    )
    env["LD_LIBRARY_PATH"] = os.pathsep.join(
        [str(install / "lib"), str(cuda / "lib64"),
         str(cuda / "targets/x86_64-linux/lib")]
        + clean_search_path(env.get("LD_LIBRARY_PATH", ""))
    )

    return str(python), env


def verify_installations():
    # Validate both imports before starting any timed runs.
    # Also verify the loaded native libraries, not just the Python package.
    check = r"""
import os, sys
from pathlib import Path
import numpy
import oskar
from oskar import _settings_lib
oskar.SettingsTree("oskar_sim_interferometer")
prefix = Path(os.environ["VIRTUAL_ENV"]).resolve()
install = Path(os.environ["OSKAR_DIR"]).resolve()
package = Path(oskar.__file__).resolve()
ext = Path(_settings_lib.__file__).resolve()
assert prefix in package.parents, f"Wrong Python package: {package}"
assert prefix in ext.parents, f"Wrong extension: {ext}"
libraries = set()
with open("/proc/self/maps") as f:
    for line in f:
        fields = line.split(maxsplit=5)
        if len(fields) == 6:
            path = Path(fields[5].strip())
            if path.is_absolute() and path.name.startswith("liboskar") and ".so" in path.name:
                libraries.add(path.resolve())
assert libraries, "No shared OSKAR libraries found in process maps"
assert all(install in path.parents for path in libraries), f"Wrong OSKAR libraries: {libraries}"
print("Python:", sys.version)
print("NumPy:", numpy.__version__)
print("OSKAR package:", package)
print("OSKAR extension:", ext)
print("OSKAR libraries:", *sorted(map(str, libraries)), sep="\n")
"""
    for version, env_name in (("original", ORIGINAL), ("optimised", OPTIMISED)):
        python, env = native_environment(env_name)
        log_path = OUTDIR / f"{version}_installation.txt"
        with log_path.open("w") as log:
            completed = subprocess.run(
                [python, "-c", check], env=env, cwd=OUTDIR,
                stdout=log, stderr=subprocess.STDOUT
            )
        if completed.returncode:
            raise RuntimeError(f"{version} installation check failed; see {log_path}")


verify_installations()


# ============================================================
# NVML initialisation
# ============================================================

nvml.nvmlInit()


def get_gpu_handle():
    # Resolve CUDA logical device 0 to its physical PCI bus ID. This avoids
    # assuming that a Slurm GPU number equals an NVML device index.
    cuda = ctypes.CDLL("libcudart.so.12")
    count = ctypes.c_int()
    rc = cuda.cudaGetDeviceCount(ctypes.byref(count))
    if rc != 0 or count.value != 1:
        raise RuntimeError(f"Expected one CUDA-visible GPU: count={count.value}, CUDA error={rc}")
    pci = ctypes.create_string_buffer(32)
    rc = cuda.cudaDeviceGetPCIBusId(pci, len(pci), 0)
    if rc != 0:
        raise RuntimeError(f"Cannot resolve CUDA GPU PCI bus ID: {rc}")
    handle = nvml.nvmlDeviceGetHandleByPciBusId(pci.value.decode())
    gpu_uuid = os.environ.get("GPU_UUID", "")
    actual_uuid = nvml.nvmlDeviceGetUUID(handle)
    if isinstance(actual_uuid, bytes):
        actual_uuid = actual_uuid.decode()
    if gpu_uuid and actual_uuid != gpu_uuid:
        raise RuntimeError(f"GPU UUID mismatch: {actual_uuid} != {gpu_uuid}")
    return handle


handle = get_gpu_handle()

print("GPU name:", nvml.nvmlDeviceGetName(handle))
print("GPU UUID:", nvml.nvmlDeviceGetUUID(handle))


# ============================================================
# Cumulative GPU energy counter
# ============================================================

def get_energy():

    # NVML returns cumulative energy in millijoules.
    # Convert to joules.

    return (
        nvml.nvmlDeviceGetTotalEnergyConsumption(handle)
        / 1000.0
    )


print("Initial GPU energy counter:", get_energy(), "J")


# ============================================================
# Read GPU metrics
# ============================================================

def read_gpu_metrics():

    util = nvml.nvmlDeviceGetUtilizationRates(handle)

    mem = nvml.nvmlDeviceGetMemoryInfo(handle)

    return {

        "power_w":
            nvml.nvmlDeviceGetPowerUsage(handle) / 1000.0,

        "energy_counter_j":
            get_energy(),

        "gpu_util_pct":
            util.gpu,

        "memory_util_pct":
            util.memory,

        "memory_used_mib":
            mem.used / (1024 ** 2),

        "memory_total_mib":
            mem.total / (1024 ** 2),

        "sm_clock_mhz":
            nvml.nvmlDeviceGetClockInfo(
                handle, nvml.NVML_CLOCK_SM
            ),

        "memory_clock_mhz":
            nvml.nvmlDeviceGetClockInfo(
                handle, nvml.NVML_CLOCK_MEM
            ),

        "temperature_c":
            nvml.nvmlDeviceGetTemperature(
                handle, nvml.NVML_TEMPERATURE_GPU
            )
    }


# ============================================================
# GPU monitoring thread
# ============================================================

def monitor_gpu(stop_event, samples, start_time, errors):

    while not stop_event.is_set():

        try:

            metrics = read_gpu_metrics()

            metrics["time_s"] = (
                time.perf_counter() - start_time
            )

            samples.append(metrics)

        except Exception as error:

            errors.append(error)
            return

        stop_event.wait(INTERVAL)


# ============================================================
# Numerical integration using trapezoidal rule
# ============================================================

def integrate(samples, key):

    integral = 0.0

    for i in range(1, len(samples)):

        dt = (
            samples[i]["time_s"]
            - samples[i - 1]["time_s"]
        )

        v1 = samples[i - 1][key]
        v2 = samples[i][key]

        integral += 0.5 * (v1 + v2) * dt

    return integral


# ============================================================
# Time-weighted average
# ============================================================

def time_average(samples, key):

    duration = (
        samples[-1]["time_s"]
        - samples[0]["time_s"]
    )

    if duration <= 0:

        return statistics.mean(
            s[key] for s in samples
        )

    return integrate(samples, key) / duration


# ============================================================
# Generic CSV writer
# ============================================================

def save_csv(filename, rows):

    if not rows:
        return

    # Write temporary file first to avoid incomplete CSVs
    # if the job is interrupted during writing.

    temporary = filename.with_suffix(".tmp")

    with open(temporary, "w", newline="") as f:

        writer = csv.DictWriter(
            f,
            fieldnames=list(rows[0].keys())
        )

        writer.writeheader()
        writer.writerows(rows)

    temporary.replace(filename)


# ============================================================
# Execute one benchmark
# ============================================================

def run_benchmark(version, env_name, size, repetition):

    name = f"{version}_{size}x{size}_rep{repetition}"

    print("\n" + "=" * 60)

    print("Version       :", version)
    print("Configuration :", size, "x", size)
    print("Repetition    :", repetition)
    print("Chunk size    :", CHUNK)

    print("=" * 60)

    # Isolate relative Measurement Set outputs and per-run temporary files.
    run_dir = OUTDIR / name
    run_dir.mkdir(exist_ok=False)
    run_tmp = TMPDIR / name
    run_tmp.mkdir(exist_ok=False)

    python, env = native_environment(env_name)
    env["TMPDIR"] = str(run_tmp)
    env["OUTDIR"] = str(run_dir)
    env["OSKAR_RUN_DIR"] = str(run_dir)

    command = [python, PYTHON_SCRIPT] + [str(size)] * 4 + [str(CHUNK)]

    print("Interpreter:", python)
    print("OSKAR_DIR  :", env["OSKAR_DIR"])
    print("Run directory:", run_dir)

    samples = []
    errors = []

    stop_event = threading.Event()

    # --------------------------------------------------------
    # Initial GPU state
    # --------------------------------------------------------

    initial = read_gpu_metrics()

    initial["time_s"] = 0.0

    # --------------------------------------------------------
    # Start energy and time measurements
    # --------------------------------------------------------

    energy_start = get_energy()
    initial["energy_counter_j"] = energy_start
    samples.append(initial)

    start_time = time.perf_counter()

    monitor = threading.Thread(
        target=monitor_gpu,
        args=(
            stop_event,
            samples,
            start_time,
            errors
        )
    )

    monitor.start()

    log_file = OUTDIR / f"{name}.log"

    try:

        with open(log_file, "w") as log:

            subprocess.run(
                command,
                cwd=run_dir,
                env=env,
                stdout=log,
                stderr=subprocess.STDOUT,
                check=True
            )

    finally:

        end_time = time.perf_counter()

        try:
            energy_end = get_energy()
        finally:
            stop_event.set()
            monitor.join()

    elapsed = end_time - start_time

    # --------------------------------------------------------
    # Final GPU state
    # --------------------------------------------------------

    final = read_gpu_metrics()

    final["time_s"] = elapsed
    final["energy_counter_j"] = energy_end

    samples = [
        s for s in samples
        if s["time_s"] <= elapsed
    ]

    samples.append(final)

    samples.sort(key=lambda s: s["time_s"])

    if errors:

        raise RuntimeError(
            f"GPU monitoring failed: {errors[0]}"
        )

    # --------------------------------------------------------
    # Energy calculations
    # --------------------------------------------------------

    energy_j = energy_end - energy_start

    if energy_j <= 0:

        raise RuntimeError(
            "GPU energy counter did not increase; check the GPU selection or counter resolution."
        )

    # Independent estimate from sampled power

    integrated_energy_j = integrate(
        samples, "power_w"
    )

    average_power_w = energy_j / elapsed

    # Energy-Delay Product

    edp = energy_j * elapsed

    # --------------------------------------------------------
    # Aggregate GPU resource metrics
    # --------------------------------------------------------

    peak_memory_mib = max(
        s["memory_used_mib"]
        for s in samples
    )

    peak_memory_pct = max(
        100.0
        * s["memory_used_mib"]
        / s["memory_total_mib"]
        for s in samples
    )

    result = {

        "version": version,

        "gpu_uuid": nvml.nvmlDeviceGetUUID(handle),

        "size_t": size,

        "size_f": size,

        "chunk_size": CHUNK,

        "repetition": repetition,

        "execution_time_s": elapsed,

        "energy_j": energy_j,

        "energy_kj": energy_j / 1000.0,

        "integrated_energy_j": integrated_energy_j,

        "average_power_w": average_power_w,

        "peak_power_w": max(
            s["power_w"] for s in samples
        ),

        "average_gpu_util_pct":
            time_average(samples, "gpu_util_pct"),

        "average_memory_util_pct":
            time_average(samples, "memory_util_pct"),

        "average_memory_mib":
            time_average(samples, "memory_used_mib"),

        "peak_memory_mib": peak_memory_mib,

        "peak_memory_gib":
            peak_memory_mib / 1024.0,

        "peak_memory_pct": peak_memory_pct,

        "initial_memory_mib":
            initial["memory_used_mib"],

        "average_sm_clock_mhz":
            time_average(samples, "sm_clock_mhz"),

        "average_memory_clock_mhz":
            time_average(samples, "memory_clock_mhz"),

        "average_temperature_c":
            time_average(samples, "temperature_c"),

        "peak_temperature_c": max(
            s["temperature_c"] for s in samples
        ),

        "edp_j_s": edp,

        "edp_kj_s": edp / 1000.0,

        "number_of_samples": len(samples)
    }

    # --------------------------------------------------------
    # Save temporal measurements
    # --------------------------------------------------------

    for sample in samples:

        sample["relative_energy_j"] = (
            sample["energy_counter_j"] - energy_start
        )

    save_csv(
        OUTDIR / f"{name}.csv",
        samples
    )

    # --------------------------------------------------------
    # Display results
    # --------------------------------------------------------

    print(f"Execution time    : {elapsed:.3f} s")

    print(f"GPU energy        : {energy_j:.3f} J")

    print(
        f"Integrated energy : "
        f"{integrated_energy_j:.3f} J"
    )

    print(
        f"Average power     : "
        f"{average_power_w:.2f} W"
    )

    print(
        f"Peak power        : "
        f"{result['peak_power_w']:.2f} W"
    )

    print(
        f"GPU utilisation   : "
        f"{result['average_gpu_util_pct']:.2f} %"
    )

    print(
        f"Memory activity   : "
        f"{result['average_memory_util_pct']:.2f} %"
    )

    print(
        f"Peak VRAM         : "
        f"{result['peak_memory_gib']:.3f} GiB"
    )

    print(
        f"EDP               : "
        f"{result['edp_kj_s']:.3f} kJ.s"
    )

    return result


# ============================================================
# Aggregate benchmark repetitions
# ============================================================

def compute_summary(results):

    summary = []

    metrics = [

        "execution_time_s",

        "energy_j",

        "energy_kj",

        "integrated_energy_j",

        "average_power_w",

        "peak_power_w",

        "average_gpu_util_pct",

        "average_memory_util_pct",

        "average_memory_mib",

        "peak_memory_gib",

        "peak_memory_pct",

        "average_sm_clock_mhz",

        "average_memory_clock_mhz",

        "average_temperature_c",

        "peak_temperature_c",

        "edp_kj_s"
    ]

    for size in SIZES:

        for version in ["original", "optimised"]:

            selected = [

                r for r in results

                if r["version"] == version

                and r["size_t"] == size
            ]

            if not selected:
                continue

            row = {

                "version": version,

                "size_t": size,

                "size_f": size,

                "repetitions": len(selected)
            }

            for metric in metrics:

                values = [
                    r[metric] for r in selected
                ]

                row[f"{metric}_mean"] = (
                    statistics.mean(values)
                )

                row[f"{metric}_std"] = (

                    statistics.stdev(values)

                    if len(values) > 1

                    else 0.0
                )

            summary.append(row)

    return summary


# ============================================================
# Direct comparison: original vs optimised
# ============================================================

def compute_comparison(summary):

    comparison = []

    for size in SIZES:

        original = next(

            (
                r for r in summary

                if r["version"] == "original"

                and r["size_t"] == size
            ),

            None
        )

        optimised = next(

            (
                r for r in summary

                if r["version"] == "optimised"

                and r["size_t"] == size
            ),

            None
        )

        if original is None or optimised is None:
            continue

        # Only compare configurations with equal repetitions

        if original["repetitions"] != optimised["repetitions"]:
            continue

        t0 = original["execution_time_s_mean"]
        t1 = optimised["execution_time_s_mean"]

        e0 = original["energy_j_mean"]
        e1 = optimised["energy_j_mean"]

        p0 = original["average_power_w_mean"]
        p1 = optimised["average_power_w_mean"]

        u0 = original["average_gpu_util_pct_mean"]
        u1 = optimised["average_gpu_util_pct_mean"]

        m0 = original["peak_memory_gib_mean"]
        m1 = optimised["peak_memory_gib_mean"]

        edp0 = original["edp_kj_s_mean"]
        edp1 = optimised["edp_kj_s_mean"]

        row = {

            "size_t": size,

            "size_f": size,

            "repetitions": original["repetitions"],

            "original_time_s": t0,

            "optimised_time_s": t1,

            "speedup": t0 / t1,

            "time_reduction_pct":
                100.0 * (1.0 - t1 / t0),

            "original_energy_kj": e0 / 1000.0,

            "optimised_energy_kj": e1 / 1000.0,

            "energy_savings_pct":
                100.0 * (1.0 - e1 / e0),

            "energy_efficiency_gain":
                e0 / e1,

            "original_power_w": p0,

            "optimised_power_w": p1,

            "power_variation_pct":
                100.0 * (p1 / p0 - 1.0),

            "original_gpu_util_pct": u0,

            "optimised_gpu_util_pct": u1,

            "gpu_util_gain_percentage_points":
                u1 - u0,

            "original_peak_memory_gib": m0,

            "optimised_peak_memory_gib": m1,

            "memory_variation_pct":
                100.0 * (m1 / m0 - 1.0),

            "original_edp_kj_s": edp0,

            "optimised_edp_kj_s": edp1,

            "edp_improvement":
                edp0 / edp1,

            "edp_reduction_pct":
                100.0 * (1.0 - edp1 / edp0)
        }

        comparison.append(row)

    return comparison


# ============================================================
# Main benchmark loop
# ============================================================

results = []

try:

    for size in SIZES:

        for repetition in range(1, REPS + 1):

            # Alternate execution order to reduce bias

            if repetition % 2 == 1:

                versions = [

                    ("original", ORIGINAL),

                    ("optimised", OPTIMISED)
                ]

            else:

                versions = [

                    ("optimised", OPTIMISED),

                    ("original", ORIGINAL)
                ]

            for version, env_name in versions:

                print(
                    f"\nCooldown: {COOLDOWN} seconds"
                )

                time.sleep(COOLDOWN)

                result = run_benchmark(
                    version,
                    env_name,
                    size,
                    repetition
                )

                results.append(result)

                # Save individual results

                save_csv(
                    OUTDIR / "benchmark_results.csv",
                    results
                )

                # Save aggregated statistics

                summary = compute_summary(results)

                save_csv(
                    OUTDIR / "benchmark_summary.csv",
                    summary
                )

                # Save direct comparison

                comparison = compute_comparison(summary)

                save_csv(
                    OUTDIR / "benchmark_comparison.csv",
                    comparison
                )

finally:

    nvml.nvmlShutdown()


# ============================================================
# Final comparison
# ============================================================

print("\n" + "=" * 60)

print("FINAL BENCHMARK COMPARISON")

print("=" * 60)

for row in compute_comparison(compute_summary(results)):

    print(
        f"\nConfiguration: "
        f"{row['size_t']} x {row['size_f']}"
    )

    print(
        f"Speedup          : "
        f"{row['speedup']:.3f} x"
    )

    print(
        f"Energy savings   : "
        f"{row['energy_savings_pct']:.2f} %"
    )

    print(
        f"Power variation  : "
        f"{row['power_variation_pct']:.2f} %"
    )

    print(
        f"GPU activity gain: "
        f"{row['gpu_util_gain_percentage_points']:.2f} pp"
    )

    print(
        f"Memory variation : "
        f"{row['memory_variation_pct']:.2f} %"
    )

    print(
        f"EDP improvement  : "
        f"{row['edp_improvement']:.3f} x"
    )

print("\nResults stored in:", OUTDIR)

