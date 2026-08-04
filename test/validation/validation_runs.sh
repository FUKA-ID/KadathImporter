#!/bin/env bash
set -euo pipefail

transpose_data() {
awk -F'\t' '
{
    for (i = 1; i <= NF; i++) {
        col[i, NR] = $i
    }
    if (NF > maxNF) maxNF = NF
}
END {
    for (i = 1; i <= maxNF; i++) {
        for (j = 1; j <= NR; j++) {
            printf "%s%s", col[i, j], (j < NR ? "\t" : "\n")
        }
    }
}
' $1> transposed_$1
rm $1
}


SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
EXE=${SCRIPT_DIR}/build/import_test_v2_standalone
PEXE=

ID_DIR=${HOME_KADATH}/codes/PythonTools/Example_id

mkdir -p ${SCRIPT_DIR}/comparisons/BH
cd ${SCRIPT_DIR}/comparisons/BH

OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/converged_BH_TOTAL_BC.0.5.0.0.09.info BH
OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/converged_BH_TOTAL_BC.0.5.0.0.09.info BHDEP
transpose_data BHDEP_data.tsv
diff -q BH_data.tsv transposed_BHDEP_data.tsv && echo "BH validation passed."

cd -

mkdir -p ${SCRIPT_DIR}/comparisons/NS
cd ${SCRIPT_DIR}/comparisons/NS

OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/converged_NS_TOTAL_BC.togashi.2.23.-0.4.0.11.info NS
OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/converged_NS_TOTAL_BC.togashi.2.23.-0.4.0.11.info NSDEP
transpose_data NSDEP_data.tsv
diff -q NS_data.tsv transposed_NSDEP_data.tsv && echo "NS validation passed."

cd -

mkdir -p ${SCRIPT_DIR}/comparisons/BNS
cd ${SCRIPT_DIR}/comparisons/BNS

OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/BNS_TOTAL.togashi.30.6.0.0.2.8.q1.0.0.09.info BNS
OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/BNS_TOTAL.togashi.30.6.0.0.2.8.q1.0.0.09.info BNSDEP
transpose_data BNSDEP_data.tsv
diff -q BNS_data.tsv transposed_BNSDEP_data.tsv && echo "BNS validation passed."

cd -

mkdir -p ${SCRIPT_DIR}/comparisons/BBH
cd ${SCRIPT_DIR}/comparisons/BBH

OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/converged_BBH_TOTAL_BC.10.0.0.1.q1.0.0.09.info BBH
OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/converged_BBH_TOTAL_BC.10.0.0.1.q1.0.0.09.info BBHDEP
transpose_data BBHDEP_data.tsv
diff -q BBH_data.tsv transposed_BBHDEP_data.tsv && echo "BBH validation passed."

cd -

mkdir -p ${SCRIPT_DIR}/comparisons/BHNS
cd ${SCRIPT_DIR}/comparisons/BHNS

OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/converged_BHNS_ECC_RED.togashi.35.0.6.0.52.3.6.q0.487603.0.1.11.info BHNS
OMP_NUM_THREADS=4 mpirun -n 1 ${EXE} ${ID_DIR}/converged_BHNS_ECC_RED.togashi.35.0.6.0.52.3.6.q0.487603.0.1.11.info BHNSDEP
transpose_data BHNSDEP_data.tsv
diff -q BHNS_data.tsv transposed_BHNSDEP_data.tsv && echo "BHNS validation passed."

cd -