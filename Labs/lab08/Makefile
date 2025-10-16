CC = gcc
FLAGS = -Wall


all: clean main

server:
	$(CC) $(FLAGS) -o server server.c

client:
	$(CC) $(FLAGS) -o user user.c

main: server user
	$(CC) $(FLAGS) -o main main.c

test: clean main
	./main 6 6

tmp_clen:
	rm -f /tmp/queue /tmp/update /tmp/printer

clean: tmp_clen
	rm -f server user main

