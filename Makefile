all: sort

sort: sort.c
	module purge
	module load intel impi
	mpicc sort.c -o ./sort

run: sort
	mpirun -np 2 ./sort

run-wisteria: sort
	pjsub job.sh
# pjstat, pjdel

clean:
	rm -rf ./sort