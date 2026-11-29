MODULE := _module_raw

all: sort

sort: sort.c
	$(MODULE) purge
	$(MODULE) load intel impi
	mpicc sort.c -o ./sort

run-wisteria: sort
	pjsub job.sh

stat-wisteria:
	pjstat

#pjdel -> delete

test-mac: sort
	mpirun -np 2 ./sort

clean:
	rm -rf ./sort