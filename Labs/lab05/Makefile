CC = gcc
FLAGS = -Wall

all: zad1 zad2

zad1: clean
	$(CC) $(FLAGS) signal_reaction.c -o zad1

zad2: clean
	$(CC) $(FLAGS) catcher.c -o catcher
	$(CC) $(FLAGS) sender.c -o sender

.PHONY: test_zad1
test_zad1: zad1
	@echo "====ignore===="
	@./zad1 ignore
	@echo "==============\n"
	@echo "====handler==="
	@./zad1 handler
	@echo "==============\n"
	@echo "=====mask====="
	@./zad1 mask
	@echo "==============\n"
	@echo "=====none====="
	@./zad1 none

.PHONY: clean
clean:
	@rm -f zad1 catcher sender