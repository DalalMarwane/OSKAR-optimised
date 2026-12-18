#!/usr/bin/env python3

import argparse
import csv
import math
import ncu_report
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

from matplotlib.lines import Line2D

plt.rcParams.update({
    "font.size": 14,
    "axes.titlesize": 18,
    "axes.labelsize": 16,
    "xtick.labelsize": 14,
    "ytick.labelsize": 14,
    "legend.fontsize": 11,
    "legend.title_fontsize": 12,
})

# ==================================================
# 1. INPUT REPORTS
# ==================================================

parser = argparse.ArgumentParser(description="Compare measured FP32 rooflines")
parser.add_argument("--h100", required=True, help="H100 .ncu-rep file")
parser.add_argument("--gb200", required=True, help="GB200 .ncu-rep file")
args = parser.parse_args()
REPORTS = {"GB200": args.gb200, "H100": args.h100}

# ==================================================
# 2. HARDWARE ROOFLINE LIMITS
# ==================================================

HARDWARE = {
    "H100": {
        "FP32": {
            "peak_flops": 66_390_781_600_450.58,
            "peak_bandwidth": 3_352_317_271_030.35,
        },
        "FP64": {
            "peak_flops": 33_195_390_800_225.29,
            "peak_bandwidth": 3_352_317_271_030.35,
        },
    },

    "GB200": {
        "FP32": {
            "peak_flops": 80_661_124_025_234.58,
            "peak_bandwidth": 7_928_050_174_492.82,
        },
        "FP64": {
            "peak_flops": 40_330_562_012_617.29,
            "peak_bandwidth": 7_928_050_174_492.82,
        },
    },
}

# Colours for hardware rooflines

HARDWARE_COLORS = {
    "H100": "tab:blue",
    "GB200": "tab:orange",
}

# Marker shapes for measured kernels

HARDWARE_MARKERS = {
    "H100": "o",
    "GB200": "s",
}

# ==================================================
# 3. METRICS
# ==================================================

FADD = "smsp__sass_thread_inst_executed_op_fadd_pred_on.sum"
FMUL = "smsp__sass_thread_inst_executed_op_fmul_pred_on.sum"
FFMA = "smsp__sass_thread_inst_executed_op_ffma_pred_on.sum"

DRAM = "dram__bytes.sum"
TIME = "gpu__time_duration.sum"

# Alternative rate-based metrics

FADD_RATE = (
    "smsp__sass_thread_inst_executed_op_fadd_pred_on"
    ".sum.per_cycle_elapsed"
)

FMUL_RATE = (
    "smsp__sass_thread_inst_executed_op_fmul_pred_on"
    ".sum.per_cycle_elapsed"
)

FFMA_RATE = (
    "smsp__sass_thread_inst_executed_op_ffma_pred_on"
    ".sum.per_cycle_elapsed"
)

FFMA_DERIVED = (
    "derived__smsp__sass_thread_inst_executed_op_ffma_pred_on_x2"
)

CYCLES = "smsp__cycles_elapsed.avg.per_second"
DRAM_RATE = "dram__bytes.sum.per_second"

METRICS = [
    FADD,
    FMUL,
    FFMA,
    DRAM,
    TIME,
    FADD_RATE,
    FMUL_RATE,
    FFMA_RATE,
    FFMA_DERIVED,
    CYCLES,
    DRAM_RATE,
]

# ==================================================
# 4. EXTRACT KERNEL RESULTS
# ==================================================

def get_metric(action, metric_name):

    try:
        value = float(action[metric_name].value())

        if math.isfinite(value):
            return value

    except (KeyError, TypeError, ValueError, RuntimeError):
        pass

    return None


def extract_report(report_path, hardware_name):

    print(f"\nLoading {hardware_name} report: {report_path}")

    report = ncu_report.load_report(report_path)

    results = []
    total_actions = 0

    for range_idx in range(report.num_ranges()):

        current_range = report.range_by_idx(range_idx)

        for action_idx in range(current_range.num_actions()):

            action = current_range.action_by_idx(action_idx)
            kernel_name = action.name()

            total_actions += 1

            values = {
                metric: get_metric(action, metric)
                for metric in METRICS
            }

            # ------------------------------------------
            # GPU execution duration
            # ------------------------------------------

            duration_ns = values[TIME]

            duration_s = (
                duration_ns * 1e-9
                if duration_ns is not None
                else None
            )

            # ------------------------------------------
            # FP32 floating-point operations
            # ------------------------------------------

            total_flops = None

            # Prefer raw instruction counts.

            if all(
                values[m] is not None
                for m in [FADD, FMUL, FFMA]
            ):

                total_flops = (
                    values[FADD]
                    + values[FMUL]
                    + 2.0 * values[FFMA]
                )

            # Fall back to rate-based metrics.

            elif (
                duration_s is not None
                and duration_s > 0
                and values[CYCLES] is not None
                and values[FADD_RATE] is not None
                and values[FMUL_RATE] is not None
            ):

                ffma_rate = None

                if values[FFMA_RATE] is not None:

                    ffma_rate = 2.0 * values[FFMA_RATE]

                elif values[FFMA_DERIVED] is not None:

                    ffma_rate = values[FFMA_DERIVED]

                if ffma_rate is not None:

                    total_flops = (
                        values[FADD_RATE]
                        + values[FMUL_RATE]
                        + ffma_rate
                    ) * values[CYCLES] * duration_s

            # ------------------------------------------
            # DRAM traffic
            # ------------------------------------------

            dram_bytes = values[DRAM]

            if (
                dram_bytes is None
                and values[DRAM_RATE] is not None
                and duration_s is not None
            ):

                dram_bytes = (
                    values[DRAM_RATE] * duration_s
                )

            # ------------------------------------------
            # Achieved FP32 performance
            # ------------------------------------------

            fp32_performance = None
            arithmetic_intensity = None
            dram_bytes_per_second = None

            if duration_s is not None and duration_s > 0:

                if total_flops is not None:

                    fp32_performance = (
                        total_flops / duration_s
                    )

                if dram_bytes is not None:

                    dram_bytes_per_second = (
                        dram_bytes / duration_s
                    )

            if (
                total_flops is not None
                and dram_bytes is not None
                and dram_bytes > 0
            ):

                arithmetic_intensity = (
                    total_flops / dram_bytes
                )

            # ------------------------------------------
            # Check valid roofline coordinates
            # ------------------------------------------

            valid_roofline = (
                arithmetic_intensity is not None
                and fp32_performance is not None
                and arithmetic_intensity > 0
                and fp32_performance > 0
            )

            if valid_roofline:

                status = "valid"

            elif total_flops is None:

                status = "missing FP32 metrics"

            elif total_flops == 0:

                status = "zero FP32 operations"

            elif dram_bytes is None:

                status = "missing DRAM metrics"

            elif dram_bytes == 0:

                status = "zero DRAM traffic"

            else:

                status = "invalid duration or metrics"

            # Retain ALL kernels, including kernels
            # without valid logarithmic coordinates.

            results.append({
                "hardware": hardware_name,
                "kernel": kernel_name,
                "arithmetic_intensity": arithmetic_intensity,
                "performance_flops": fp32_performance,
                "dram_bytes_per_second": dram_bytes_per_second,
                "duration_ns": duration_ns,
                "total_flops": total_flops,
                "dram_bytes": dram_bytes,
                "valid_roofline": valid_roofline,
                "status": status,
            })

            duration_text = (
                f"{duration_ns / 1e6:.6f} ms"
                if duration_ns is not None
                else "N/A"
            )

            if valid_roofline:

                print(
                    f"{hardware_name} | {kernel_name}: "
                    f"AI={arithmetic_intensity:.3f} FLOP/byte, "
                    f"Performance="
                    f"{fp32_performance / 1e12:.3f} TFLOP/s, "
                    f"Duration={duration_text}"
                )

            else:

                print(
                    f"{hardware_name} | {kernel_name}: "
                    f"Duration={duration_text}, "
                    f"Status={status}"
                )

    print(
        f"\n{hardware_name}: "
        f"{total_actions} profiled kernel invocations"
    )

    print(
        f"{hardware_name}: "
        f"{len(set(r['kernel'] for r in results))} "
        f"distinct kernel names"
    )

    return results


# ==================================================
# 5. LOAD BOTH REPORTS
# ==================================================

results = []

for hardware_name, report_path in REPORTS.items():

    hardware_results = extract_report(
        report_path,
        hardware_name
    )

    results.extend(hardware_results)

if not results:

    raise RuntimeError(
        "No kernel measurements were extracted."
    )

print(f"\nTotal kernel measurements: {len(results)}")

# ==================================================
# 5.1 TOTAL EXECUTION TIME FROM NSIGHT SYSTEMS
# ==================================================

# Total cumulative kernel execution time in nanoseconds.
# Extracted from Nsight Systems (cuda_gpu_kern_sum).

NSYS_KERNEL_TIMES = {
    "oskar_xcorr_NON_SM_cudak":                    108968303140,
    "dftw_m2m_2d_float":                             2306530746,
    "evaluate_dipole_pattern_float":                 1157239990,
    "mem_norm_matrix_float":                        1032482186,
    "mem_mul_mm_m_float":                            990722115,
    "evaluate_jones_R_float":                        896252539,
    "convert_enu_directions_to_theta_phi_float":      840631647,
    "mem_mul_cm_m_float":                            755084961,
    "convert_relative_directions_to_enu_directions_float":
                                                     674582395,
    "evaluate_element_weights_dft_float":            553708929,
    "blank_below_horizon_matrix_float":              536935377,
    "evaluate_jones_K_float":                       293107806,
    "update_horizon_mask_float":                    261635777,
    "prefix_sum_int":                               191496511,
    "scale_flux_with_frequency_float":                7859424,
    "copy_source_data_float":                         4562336,
    "convert_ecef_to_station_uvw_float":               1781312,
    "mem_set_value_real_c_float":                       362912,
    "mem_set_value_real_r_float":                       351680,
}

# Total cumulative GPU kernel duration

TOTAL_GPU_TIME = sum(NSYS_KERNEL_TIMES.values())

# Relative execution-time weights

KERNEL_WEIGHTS = {
    kernel: duration / TOTAL_GPU_TIME
    for kernel, duration in NSYS_KERNEL_TIMES.items()
}

# Assign Nsight Systems execution times to roofline points.
# The same reference weights are used for both architectures.

for result in results:

    kernel_name = result["kernel"]

    if kernel_name in NSYS_KERNEL_TIMES:

        duration = NSYS_KERNEL_TIMES[kernel_name]

        result["total_kernel_time_ns"] = duration

        result["total_kernel_time_ms"] = duration / 1e6

    else:

        print(
            f"WARNING: No NSYS execution time "
            f"available for {kernel_name}"
        )

        result["total_kernel_time_ns"] = 0.0
        result["total_kernel_time_ms"] = 0.0

# Separate valid and invalid roofline coordinates.

valid_results = [
    r for r in results
    if r["valid_roofline"]
]

invalid_results = [
    r for r in results
    if not r["valid_roofline"]
]

# Display execution-time distribution.

print("\nNSIGHT SYSTEMS KERNEL EXECUTION TIMES")

for kernel, duration in sorted(
    NSYS_KERNEL_TIMES.items(),
    key=lambda item: item[1],
    reverse=True
):

    weight = KERNEL_WEIGHTS[kernel] * 100

    print(
        f"{kernel:55s} | "
        f"{duration / 1e6:12.4f} ms | "
        f"{weight:8.4f}%"
    )

print(
    f"\nTotal cumulative GPU kernel time: "
    f"{TOTAL_GPU_TIME / 1e9:.4f} s"
)

# ==================================================
# 6. EXPORT COMBINED CSV
# ==================================================

csv_path = "oskar_roofline_comparison.csv"

with open(csv_path, "w", newline="") as csvfile:

    fieldnames = [
        "hardware",
        "kernel",
        "arithmetic_intensity",
        "performance_flops",
        "dram_bytes_per_second",
        "duration_ns",
        "total_kernel_time_ns",
        "total_kernel_time_ms",
        "total_flops",
        "dram_bytes",
        "invocations",
        "valid_roofline",
        "status",
    ]

    writer = csv.DictWriter(
        csvfile,
        fieldnames=fieldnames
    )

    writer.writeheader()
    writer.writerows(results)

print(f"\nCombined CSV exported: {csv_path}")


# ==================================================
# 7. ASSIGN ONE COLOUR PER KERNEL NAME
# ==================================================

kernel_names = sorted({
    result["kernel"] for result in results
})

cmap = plt.get_cmap(
    "tab20" if len(kernel_names) <= 20 else "turbo"
)

kernel_colors = {
    name: (
        cmap(i % 20)
        if len(kernel_names) <= 20
        else cmap(i / max(len(kernel_names) - 1, 1))
    )
    for i, name in enumerate(kernel_names)
}


# ==================================================
# 8. DETERMINE PLOT LIMITS
# ==================================================

intensities = [
    r["arithmetic_intensity"]
    for r in valid_results
]

performances = [
    r["performance_flops"]
    for r in valid_results
]

all_ridge_points = []

for hardware_name, precisions in HARDWARE.items():

    for precision, limits in precisions.items():

        ridge = (
            limits["peak_flops"]
            / limits["peak_bandwidth"]
        )

        all_ridge_points.append(ridge)

x_values = intensities + all_ridge_points

x_min = min(x_values) / 10
x_max = max(x_values) * 10

number_of_points = 300

log_min = math.log10(x_min)
log_max = math.log10(x_max)

x = [
    10 ** (
        log_min
        + i * (log_max - log_min)
        / (number_of_points - 1)
    )
    for i in range(number_of_points)
]


# ==================================================
# 9. CREATE ROOFLINE PLOT
# ==================================================

fig, ax = plt.subplots(figsize=(16, 10))

# --------------------------------------------------
# Plot hardware rooflines
# --------------------------------------------------

for hardware_name, precisions in HARDWARE.items():

    hardware_color = HARDWARE_COLORS[hardware_name]

    bandwidth = precisions["FP32"]["peak_bandwidth"]

    memory_roof = [
        bandwidth * intensity
        for intensity in x
    ]

    ax.plot(
        x,
        memory_roof,
        color=hardware_color,
        linestyle=":",
        linewidth=2,
        alpha=0.8,
    )

    # FP32 and FP64 compute roofs

    for precision, limits in precisions.items():

        peak_flops = limits["peak_flops"]
        peak_bandwidth = limits["peak_bandwidth"]

        ridge = peak_flops / peak_bandwidth

        roofline = [
            min(
                intensity * peak_bandwidth,
                peak_flops
            )
            for intensity in x
        ]

        linestyle = (
            "-" if precision == "FP32" else "--"
        )

        ax.plot(
            x,
            roofline,
            color=hardware_color,
            linestyle=linestyle,
            linewidth=2.5,
        )

        ax.axvline(
            ridge,
            color=hardware_color,
            linestyle="-.",
            linewidth=1,
            alpha=0.5,
        )

        print(
            f"{hardware_name} {precision}: "
            f"Peak={peak_flops / 1e12:.2f} TFLOP/s, "
            f"Bandwidth={peak_bandwidth / 1e12:.2f} TB/s, "
            f"Ridge={ridge:.2f} FLOP/byte"
        )


# ==================================================
# 10. PLOT MEASURED KERNELS
# ==================================================

# Marker area limits (points squared).
#
# Set MIN_MARKER_SIZE = 0 for strict proportionality.
# A positive minimum keeps short kernels visible.

MIN_MARKER_SIZE = 30
MAX_MARKER_SIZE = 1800

# Available modes:
# "linear" : area proportional to execution time,
#            subject to minimum visibility.
# "log"    : logarithmic scaling for large time ranges.

SIZE_SCALING = "linear"

positive_times = [
    r["total_kernel_time_ns"]
    for r in results
    if r["total_kernel_time_ns"] > 0
]

if not positive_times:

    raise RuntimeError(
        "No valid GPU execution durations were found."
    )

min_time = min(positive_times)
max_time = max(positive_times)


def get_marker_size(duration):

    if duration <= 0:

        return MIN_MARKER_SIZE

    if SIZE_SCALING == "log":

        if max_time > min_time:

            normalized_time = (
                math.log10(duration / min_time)
                / math.log10(max_time / min_time)
            )

        else:

            normalized_time = 1.0

        return (
            MIN_MARKER_SIZE
            + (MAX_MARKER_SIZE - MIN_MARKER_SIZE)
            * normalized_time
        )

    # Linear proportionality between marker area
    # and GPU execution duration.

    marker_size = (
        MAX_MARKER_SIZE * duration / max_time
    )

    return max(
        MIN_MARKER_SIZE,
        marker_size
    )


# Draw large markers first so that smaller markers
# are not hidden behind the cross-correlation kernel.

sorted_results = sorted(
    valid_results,
    key=lambda r: r["total_kernel_time_ns"],
    reverse=True
)

for result in sorted_results:

    hardware_name = result["hardware"]
    kernel_name = result["kernel"]

    duration = result["total_kernel_time_ns"]

    marker_size = get_marker_size(duration)

    result["marker_area"] = marker_size

    ax.scatter(
        result["arithmetic_intensity"],
        result["performance_flops"],
        color=kernel_colors[kernel_name],
        marker=HARDWARE_MARKERS[hardware_name],
        s=marker_size,
        edgecolors="black",
        linewidths=0.8,
        alpha=0.75,
        zorder=5,
    )

# ==================================================
# 11. LEGENDS
# ==================================================

# --------------------------------------------------
# Kernel legend: colour identifies kernel name.
# --------------------------------------------------

kernel_handles = [
    Line2D(
        [0], [0],
        marker="o",
        linestyle="None",
        color=kernel_colors[name],
        markeredgecolor="black",
        markersize=7,
        label=name,
    )
    for name in kernel_names
]

kernel_legend = fig.legend(
    handles=kernel_handles,
    title="OSKAR kernels (colour)",
    loc="lower center",
    bbox_to_anchor=(0.5, 0.01),
    fontsize=10,
    title_fontsize=12,
    ncol=3,
    framealpha=0.9,
)



# --------------------------------------------------
# Hardware legend: marker identifies GPU.
# --------------------------------------------------

hardware_handles = [
    Line2D(
        [0], [0],
        marker=HARDWARE_MARKERS[name],
        linestyle="None",
        color="black",
        markersize=8,
        label=name,
    )
    for name in REPORTS
]


# --------------------------------------------------
# Roofline legend: colour = hardware,
# line style = precision.
# --------------------------------------------------

roofline_handles = []

for hardware_name in REPORTS:

    color = HARDWARE_COLORS[hardware_name]

    roofline_handles.extend([
        Line2D(
            [0], [0],
            color=color,
            linestyle="-",
            linewidth=2.5,
            label=f"{hardware_name} FP32 roof",
        ),

        Line2D(
            [0], [0],
            color=color,
            linestyle="--",
            linewidth=2.5,
            label=f"{hardware_name} FP64 roof",
        ),

        Line2D(
            [0], [0],
            color=color,
            linestyle=":",
            linewidth=2,
            label=f"{hardware_name} DRAM roof",
        ),
    ])

hardware_legend = ax.legend(
    handles=hardware_handles + roofline_handles,
    title="Hardware and rooflines",
    loc="upper right",
    fontsize=11,
    title_fontsize=12,
    framealpha=0.9,
)

ax.add_artist(hardware_legend)


# --------------------------------------------------
# Execution time legend
# --------------------------------------------------

time_values = sorted(set([
    min_time,
    math.sqrt(min_time * max_time),
    max_time,
]))

time_handles = []

for duration in time_values:

    # Exactly the same scaling as the scatter plot.

    marker_size = get_marker_size(duration)

    time_handles.append(
        Line2D(
            [0], [0],
            marker="o",
            linestyle="None",
            color="gray",
            markeredgecolor="black",
            markersize=math.sqrt(marker_size),
            label=f"{duration / 1e6:.4f} ms",
        )
    )

time_legend = ax.legend(
    handles=time_handles,
    title=(
        f"Profiled GPU execution time\n"
        f"({SIZE_SCALING} area scaling)"
    ),
    loc="lower right",
    fontsize=12,
    title_fontsize=13,
    framealpha=0.95,
    borderpad=1.5,
    labelspacing=1.8,
    handlelength=3.0,
    handletextpad=1.5,
    borderaxespad=1.0,
)

ax.add_artist(time_legend)


# ==================================================
# 12. FORMATTING
# ==================================================

ax.tick_params(axis="both", which="major", labelsize=14)

ax.set_xscale("log")
ax.set_yscale("log")

ax.set_xlim(x_min, x_max)

peak_values = [
    limits["peak_flops"]
    for precisions in HARDWARE.values()
    for limits in precisions.values()
]

if performances:

    y_min = min(performances) / 10

else:

    y_min = min(peak_values) / 1e5

y_max = max(
    performances + peak_values
) * 5

ax.set_ylim(y_min, y_max)

ax.set_xlabel(
    "Arithmetic Intensity (FLOP/byte)",
    fontsize=16
)

ax.set_ylabel(
    "Achieved Performance (FLOP/s)",
    fontsize=16
)

ax.set_title(
    "OSKAR Kernel Roofline Comparison: H100 vs GB200",
    fontsize=18
)

ax.grid(
    True,
    which="both",
    linestyle="--",
    alpha=0.35
)

fig.canvas.draw()
legend_height = kernel_legend.get_window_extent().height / fig.bbox.height
fig.tight_layout(rect=(0, legend_height + 0.04, 1, 1))


# ==================================================
# 13. SAVE AND DISPLAY
# ==================================================

OUTPUT_PLOT = "oskar_h100_gb200_roofline_comparison.png"

plt.savefig(
    OUTPUT_PLOT,
    dpi=300,
    bbox_inches="tight"
)

print(f"\nRoofline plot saved: {OUTPUT_PLOT}")

plt.close()
