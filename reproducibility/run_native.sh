#!/usr/bin/env bash
set -euo pipefail
version=$1; shift
case "$version" in
  original) name=oskar_h100 ;;
  optimised) name=oskar_h100_optimised ;;
  *) exit 2 ;;
esac
: "${SCRATCH:?}"
export VIRTUAL_ENV="$SCRATCH/environments/$name"
export OSKAR_DIR="$SCRATCH/installations/$name"
export OSKAR_LIB_DIR="$OSKAR_DIR/lib"
export OSKAR_INC_DIR="$OSKAR_DIR/include"
unset PYTHONPATH PYTHONHOME OSKAR_SRC
export PYTHONNOUSERSITE=1
export PATH="$VIRTUAL_ENV/bin:$OSKAR_DIR/bin:$PATH"
# Run from a neutral, module-only environment: never activate either venv first.
export LD_LIBRARY_PATH="$OSKAR_DIR/lib:$OSKAR_DIR/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
exec "$VIRTUAL_ENV/bin/python" "$@"
