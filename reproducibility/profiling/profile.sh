#!/usr/bin/env bash
set -euo pipefail
# Run in the already loaded, correct OSKAR environment. Provide an absolute output prefix.
mode=$1; prefix=$2; shift 2
case "$mode" in
  systems)
    "${NSYS:-nsys}" profile --trace=cuda,nvtx,osrt -o "$prefix" "$@"
    "${NSYS:-nsys}" stats --report cuda_gpu_kern_sum "$prefix.nsys-rep"
    ;;
  xcorr)
    "${NCU:-ncu}" --clock-control none --kernel-name-base function \
      --kernel-name 'regex:.*xcorr_NON_SM.*' --launch-count 1 \
      --section SpeedOfLight --section MemoryWorkloadAnalysis --section SchedulerStats \
      --section WarpStateStats --section SourceCounters --import-source yes \
      -o "$prefix" "$@"
    ;;
  all)
    "${NCU:-ncu}" --clock-control none --target-processes all --kernel-name-base function \
      --kernel-id '::regex:.*:1' --set full --import-source yes -o "$prefix" "$@"
    ;;
  *) echo "Usage: $0 {systems|xcorr|all} output_prefix command [args...]" >&2; exit 2 ;;
esac
