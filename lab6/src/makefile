CC=gcc
CFLAGS=-I.

all : fact_lib.o client server

fact_lib.o : fact_lib.h fact_lib.c
	$(CC) -c fact_lib.c $(CFLAGS)

client : client.c
	$(CC) fact_lib.o client.c -o client

server : server.c
	$(CC) fact_lib.o server.c -o server

clean:
	rm server client fact_lib.o

demo:
	./server --port 8456 --tnum 2 &> /dev/null &
	./server --port 8457 --tnum 2 &> /dev/null &
	./client --k 124567 --mod 9000041 --servers servers_list.txt
	killall server
	