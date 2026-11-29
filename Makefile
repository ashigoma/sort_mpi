all: sort

sort: sort.c
	mpicc sort.c -o ./sort

test-mac: sort
	mpirun -np 2 ./sort

clean:
	rm -rf ./sort