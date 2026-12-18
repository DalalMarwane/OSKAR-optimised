#!/usr/bin/env bash
set -euo pipefail
version=$1; shift
case "$version" in
  original) image=${SIF_ORIGINAL:?} ;;
  optimised) image=${SIF_OPTIMISED:?} ;;
  *) exit 2 ;;
esac
: "${SKY_MODEL:?}" "${TELESCOPE_MODEL:?}"
driver=$1; shift
run_dir=$PWD
exec "${CONTAINER_RUNTIME:-apptainer}" exec --nv \
  --bind "$(dirname "$SKY_MODEL"):$(dirname "$SKY_MODEL"):ro" \
  --bind "$(dirname "$TELESCOPE_MODEL"):$(dirname "$TELESCOPE_MODEL"):ro" \
  --bind "$(dirname "$driver"):$(dirname "$driver"):ro" \
  --bind "$run_dir:$run_dir" --pwd "$run_dir" \
  "$image" python3 "$driver" "$@"
