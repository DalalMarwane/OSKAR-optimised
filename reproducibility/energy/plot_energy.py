#!/usr/bin/env python3
"""Generate paper-style PDF and PNG plots from benchmark_energy_h100.py CSVs."""
import argparse
import csv
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

plt.rcParams.update({
    "font.size": 10,
    "axes.titlesize": 10,
    "axes.labelsize": 9,
    "xtick.labelsize": 8,
    "ytick.labelsize": 8,
    "legend.fontsize": 9,
    "axes.spines.top": False,
    "axes.spines.right": False,
    "pdf.fonttype": 42,
    "savefig.dpi": 300,
})

VERSIONS = ("original", "optimised")
COLORS = {"original": "#4477AA", "optimised": "#EE7733"}
LABELS = {"original": "Original", "optimised": "Optimised"}

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("results_dir", type=Path)
args = parser.parse_args()
root = args.results_dir.resolve()
out = root / "figures"
out.mkdir(exist_ok=True)


def read_csv(path):
    with path.open(newline="") as f:
        return list(csv.DictReader(f))


def save(fig, name):
    for suffix in ("pdf", "png"):
        fig.savefig(out / f"{name}.{suffix}", bbox_inches="tight")
    plt.close(fig)


def style(ax):
    ax.grid(axis="y", color="0.87", linewidth=0.6)
    ax.set_axisbelow(True)


summary = read_csv(root / "benchmark_summary.csv")
results = read_csv(root / "benchmark_results.csv")
sizes = sorted({int(r["size_t"]) for r in summary})
if not sizes:
    raise ValueError("No benchmark results found")
lookup = {(r["version"], int(r["size_t"])): r for r in summary}
x = np.arange(len(sizes))
labels = [f"{n}×{n}" for n in sizes]


def summary_figure(name, metrics, nrows, ncols):
    fig, axes = plt.subplots(nrows, ncols, figsize=(3.15*ncols, 2.45*nrows),
                             squeeze=False, constrained_layout=True)
    width = 0.34
    for ax, (key, ylabel) in zip(axes.flat, metrics):
        for i, version in enumerate(VERSIONS):
            rows = [lookup.get((version, size)) for size in sizes]
            means = [float(r[key + "_mean"]) if r else np.nan for r in rows]
            stds = [float(r[key + "_std"]) if r else 0 for r in rows]
            # Show SD only where there were repeated measurements.
            has_repeats = any(r and int(r["repetitions"]) > 1 for r in rows)
            ax.bar(x + (i-.5)*width, means, width,
                   yerr=stds if has_repeats else None, capsize=2,
                   color=COLORS[version], label=LABELS[version],
                   error_kw={"linewidth": .8})
        ax.set_xticks(x, labels)
        ax.set_xlabel("Time steps × channels")
        ax.set_ylabel(ylabel)
        ax.set_ylim(bottom=0)
        style(ax)
    for ax in list(axes.flat)[len(metrics):]:
        ax.set_visible(False)
    handles, legend_labels = axes.flat[0].get_legend_handles_labels()
    fig.legend(handles, legend_labels, loc="lower center",
               bbox_to_anchor=(0.5, 1.0), ncol=2, frameon=False)
    save(fig, name)


summary_figure("energy_performance", [
    ("execution_time_s", "Execution time (s)"),
    ("energy_kj", "GPU energy (kJ)"),
    ("average_power_w", "Mean GPU power (W)"),
    ("edp_kj_s", "Energy-delay product (kJ·s)"),
], 2, 2)

summary_figure("gpu_resources", [
    ("average_gpu_util_pct", "Mean GPU utilisation (%)"),
    ("average_memory_util_pct", "Mean memory activity (%)"),
    ("peak_memory_gib", "Peak GPU memory (GiB)"),
    ("average_sm_clock_mhz", "Mean SM clock (MHz)"),
    ("average_memory_clock_mhz", "Mean memory clock (MHz)"),
    ("peak_power_w", "Peak sampled GPU power (W)"),
], 3, 2)

comparison_path = root / "benchmark_comparison.csv"
if comparison_path.exists():
    comparisons = sorted(read_csv(comparison_path), key=lambda r: int(r["size_t"]))
    if comparisons:
        fig, axes = plt.subplots(1, 3, figsize=(9.5, 2.75), constrained_layout=True)
        categories = [f'{r["size_t"]}×{r["size_f"]}' for r in comparisons]
        for ax, (key, label, reference) in zip(axes, [
                ("speedup", "Speedup (×)", 1),
                ("energy_savings_pct", "GPU energy savings (%)", 0),
                ("edp_improvement", "EDP improvement (×)", 1)]):
            values = [float(r[key]) for r in comparisons]
            ax.bar(categories, values, color=COLORS["optimised"], width=.5)
            ax.axhline(reference, color="0.4", linewidth=.8, linestyle="--")
            ax.set_xlabel("Time steps × channels")
            ax.set_ylabel(label)
            style(ax)
        save(fig, "optimisation_gains")

# Temporal plots compare corresponding actual runs (never average time axes).
for size in sizes:
    repetitions = sorted({int(r["repetition"]) for r in results
                          if int(r["size_t"]) == size})
    for rep in repetitions:
        traces = {}
        for version in VERSIONS:
            path = root / f"{version}_{size}x{size}_rep{rep}.csv"
            if path.exists():
                traces[version] = read_csv(path)
        if not traces:
            continue
        fig, axes = plt.subplots(3, 2, figsize=(7.4, 6.7),
                                 constrained_layout=True, sharex=True)
        fields = [
            ("power_w", "GPU power (W)", 1),
            ("relative_energy_j", "Cumulative GPU energy (kJ)", 1000),
            ("gpu_util_pct", "GPU utilisation (%)", 1),
            ("memory_used_mib", "GPU memory (GiB)", 1024),
            ("sm_clock_mhz", "SM clock (MHz)", 1),
            ("memory_clock_mhz", "Memory clock (MHz)", 1),
        ]
        for ax, (key, label, scale) in zip(axes.flat, fields):
            for version, trace in traces.items():
                t = [float(row["time_s"]) for row in trace]
                y = [float(row[key])/scale for row in trace]
                ax.plot(t, y, color=COLORS[version], lw=1.1,
                        label=LABELS[version])
            ax.set_ylabel(label)
            style(ax)
        for ax in axes[-1]:
            ax.set_xlabel("Elapsed time (s)")
        axes[0, 0].legend(frameon=False)
        fig.suptitle(f"{size} × {size} — repetition {rep}")
        save(fig, f"gpu_timeline_{size}x{size}_rep{rep}")

print("Figures saved to:", out)
