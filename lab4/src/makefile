CC=gcc
CFLAGS=-I.

parallel_min_max : utils.o find_min_max.o utils.h find_min_max.h
	$(CC) -o parallel_min_max utils.o find_min_max.o parallel_min_max.c $(CFLAGS)

utils.o : utils.h
	$(CC) -o utils.o -c utils.c $(CFLAGS)

find_min_max.o : utils.h find_min_max.h
	$(CC) -o find_min_max.o -c find_min_max.c $(CFLAGS)

zombie : zombies.c
	$(CC) -o zombie zombies.c $(CFLAGS)

process_memory : process_memory.c
	$(CC) -o process_memory process_memory.c $(CFLAGS)

libcalcsum.a : calc_sum.h
	$(CC) -o calc_sum.o -c calc_sum.c
	ar r libcalcsum.a calc_sum.o

psum : utils.o libcalcsum.a
	$(CC) -o psum parallel_sum.c utils.o -L. -lcalcsum $(CFLAGS)

clean :
	rm utils.o find_min_max.o parallel_min_max zombie process_memory psum
