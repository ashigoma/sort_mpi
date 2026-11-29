#!/bin/bash
cd $(dirname $0)
module purge
module load intel impi
mpicc sort.c -o ./sort
pjsub job.sh
watch -n 5 pjstat