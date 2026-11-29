#!/bin/bash
#PJM -L rscgrp=lecture-a
#PJM -L gpu=1
#PJM --mpi proc=8
#PJM --omp thread=1
#PJM -g gt83
#PJM --mail-list example@email.com
#PJM -m e
#PJM -j
#PJM -o sort.log
module load intel/2024.0.0 impi/2021.11
cd "$PJM_O_WORKDIR" || exit 1 mpiexec -n 2 ./sort