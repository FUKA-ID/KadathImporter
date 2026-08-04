#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SRC_DIR="${SCRIPT_DIR}/../../src"
READERS_DIR="${SRC_DIR}/readers"
BUILD_DIR="${SCRIPT_DIR}/build"
OUTPUT="${OUTPUT:-${BUILD_DIR}/import_test_v2_standalone}"
CXX="${CXX:-mpicxx}"
KADATH_DIR=${HOME_KADATH}
if [[ -z "${KADATH_DIR:-}" ]]; then
  echo "KADATH_DIR must be set to the root of your Kadath installation." >&2
  exit 1
fi

mkdir -p "${BUILD_DIR}"

mapfile -t READER_SOURCES < <(find "${READERS_DIR}" -maxdepth 1 -name '*.cc' | sort)

SOURCES=(
  "${SRC_DIR}/import_test_v2.cc"
  "${SRC_DIR}/importer.cc"
)
SOURCES+=("${READER_SOURCES[@]}")

INCLUDES=(
  "-I${SRC_DIR}"
  "-I${READERS_DIR}"
  "-I${KADATH_DIR}/include"
  "-I${KADATH_DIR}/include/Kadath_point_h"
)

LIBS=(
  "-L${KADATH_DIR}/lib"
  "-lkadath"
)

# Note: the last line of the this command is the component that links all of Kadath's dependencies.
# This will need to be updated based on your stack.
echo "Building ${OUTPUT}"
"${CXX}" \
  -std=c++17 \
  -O2 \
  -fopenmp \
  -D_STANDALONE_ \
  "${INCLUDES[@]}" \
  "${SOURCES[@]}" \
  "${LIBS[@]}" \
  -o "${OUTPUT}" \
  -Wl,-rpath,${GSL_ROOT}/lib:${FFTW_ROOT}/lib \
  ${HOME_KADATH}/lib/libkadath.a \
  ${GSL_ROOT}/lib/libgsl.so \
  ${GSL_ROOT}/lib/libgslcblas.so \
  ${FFTW_ROOT}/lib/libfftw3.so \
  -L${MKLROOT}/lib/ \
  -Wl,--start-group -lmkl_intel_lp64 -lmkl_sequential -lmkl_core -lmkl_blacs_intelmpi_lp64 -Wl,--end-group -lgomp -lpthread -lmkl_scalapack_lp64 -lm -ldl


echo "Done: ${OUTPUT}"