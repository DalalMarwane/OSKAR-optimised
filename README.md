# OSKAR-HPC: High-Performance Radio Interferometric Simulation

An HPC-optimised implementation of OSKAR for scalable radio interferometric simulation on modern GPU architectures, targeting the computational and data management challenges of the Square Kilometre Array (SKA).

This repository extends the original [OSKAR simulator](https://github.com/OxfordSKA/OSKAR) through GPU execution, memory-access and dataflow optimisations, supporting the development of scalable end-to-end radio astronomy processing pipelines.

## Main contributions

- **Hierarchical CUDA multi-stream execution:** channel- and station-level concurrency to improve GPU utilisation.
- **Asynchronous memory transfers:** overlap of host-to-device memory transfers with GPU kernel execution.
- **GPU kernel optimisation:** SASS-level profiling and memory-access optimisation of the cross-correlation kernel.
- **GPU-aware MPI communication:** direct GPU-to-GPU visibility transfers towards distributed processing pipelines.
- **Scalable data management:** investigation of alternative visibility storage formats and in-memory dataflow strategies.
- **Performance and energy efficiency:** evaluation across multiple generations of NVIDIA GPU architectures.

## Hardware evaluation

The implementation has been evaluated on the following NVIDIA GPU architectures:

| GPU | Architecture |
|---|---|
| NVIDIA V100 | Volta |
| NVIDIA H100 | Hopper |
| NVIDIA GB200 | Blackwell |

Performance analysis relies on NVIDIA Nsight Systems and Nsight Compute, including kernel-level profiling, GPU utilisation, memory throughput, warp stall analysis and SASS instruction analysis.

## Scientific publication

This repository accompanies research conducted at the Laboratoire d'Astrophysique de Bordeaux (LAB), within the context of SKA-France activities.

The associated publication and reproducibility artifact will be referenced here upon release.

## Installation

The optimised implementation follows the original OSKAR build system.

For general installation instructions, dependencies and configuration options, refer to the official [OSKAR Installation Guide](https://ska-telescope.gitlab.io/sim/oskar/install/install.html).

Additional HPC-specific build configurations and execution instructions will be provided in this repository.

## Reproducibility

Benchmark scripts, simulation drivers, Slurm submission scripts,
GPU profiling tools, numerical validation routines, and available
experimental results are provided in the
[reproducibility directory](./reproducibility).

The experiments cover NVIDIA H100 and GB200 architectures, including:

- CUDA multi-stream scalability.
- Sky-model chunk-size optimisation.
- GPU kernel profiling and roofline analysis.
- Energy consumption and energy-delay product (EDP).
- Visibility I/O performance and numerical validation.
- GPU-aware MPI communication.

For software requirements, experimental configurations, and
step-by-step execution instructions, see the
[Reproducibility Guide](./reproducibility/README.md).

The reproducibility artifact is under active development.

## Original OSKAR project

OSKAR has been designed to produce simulated visibility data from radio telescopes containing aperture arrays, such as those envisaged for the Square Kilometre Array.

- [Original source repository](https://github.com/OxfordSKA/OSKAR)
- [Official releases](https://github.com/OxfordSKA/OSKAR/releases)
- [Official documentation](https://ska-telescope.gitlab.io/sim/oskar/)
- [Original software DOI](https://doi.org/10.5281/zenodo.3758491)

## Acknowledgements

This work builds upon the original OSKAR simulator developed by the OSKAR development team. The original authorship and copyright notices are preserved.

## Licence

OSKAR and this derivative implementation are distributed under the terms of the 3-Clause BSD License.

Please refer to the original OSKAR documentation for licensing details concerning third-party libraries.
