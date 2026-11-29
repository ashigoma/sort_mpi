all: sort

sort: sort.c
	mpicc sort.c -o ./sort

run: sort
	mpirun -np 2 ./sort

run-wisteria: sort
	

clean:
	rm -rf ./sort