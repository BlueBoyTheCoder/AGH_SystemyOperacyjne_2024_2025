CC = gcc
FLAGS = -Wall


all: clean server client

server:
	$(CC) $(FLAGS) -o server server.c

client:
	$(CC) $(FLAGS) -o client client.c

test: server
	./server

tmp_clen:
	rm -f /tmp/client* /tmp/server	

clean: tmp_clen
	rm -f server client

