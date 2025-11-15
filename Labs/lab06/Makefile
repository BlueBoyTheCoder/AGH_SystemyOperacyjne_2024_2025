CC = gcc
FLAGS = -Wall

all: integral integral_back integral_front

integral: integral.c
	@$(CC) $(FLAGS) -o integral integral.c -lm

integral_back: integral.c
	@$(CC) $(FLAGS) -o integral_back integral_back.c -lm

integral_front: integral.c
	@$(CC) $(FLAGS) -o integral_front integral_front.c -lm

test_integral: integral
	@echo "ARGS: 0.00000005 10"
	@./integral 0.00000005 10
	@echo
	@echo "ARGS: 0.000005 10"
	@./integral 0.0000000005 10
	@echo

test_integral_b_f: clean integral_back integral_front
	@echo "ARGS: 0.0 1.0"
	@./integral_front 0.0 1.0
	@echo
	@echo "ARGS: 0.0 2.0"
	@./integral_front 0.0 2.0
	@echo
	@echo "ARGS: 1.0 2.0"
	@./integral_front 1.0 2.0
	@echo

clean:
	@rm -f integral integral_back integral_front args res