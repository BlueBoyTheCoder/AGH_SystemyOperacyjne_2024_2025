CC = gcc
FLAGS = -Wall -std=c17

countdown.o: countdown.c
	$(CC) $(FLAGS) countdown.c -o countdown.o -g

.PHONY: all
all:
	#For a moment i assume that built countdown is our main
	$(CC) $(FLAGS) countdown.c -o main.o -g

.PHONY: clean
clean:
	rm -f *.o