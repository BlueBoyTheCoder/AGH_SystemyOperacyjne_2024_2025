CC = gcc
FLAGS = -Wall -std=c17
#DEBUG = -g

flipper:
	$(CC) $(FLAGS) flipper.c -o flipper

controlsum:
	$(CC) $(FLAGS) controlsum.c -o controlsum

.PHONY: test_control_sum
test_control_sum: flipper controlsum
	./flipper art/ art_out/
	./controlsum art/ art_out/

.PHONY: test_md5sum
test_md5sum: flipper
	@echo MD5 AFTER 1st REVERSE:
	@./flipper art/ art_out/
	@md5sum art/pikachu.txt art_out/pikachu.txt
	@echo " "
	@md5sum art/notsure.txt art_out/notsure.txt
	@echo " "
	@md5sum art/isthisprogramming.txt art_out/isthisprogramming.txt
	@echo " "
	@echo MD5 AFTER 2nd REVERSE:
	@./flipper art_out/ art_out/
	@md5sum art/pikachu.txt art_out/pikachu.txt
	@echo " "
	@md5sum art/notsure.txt art_out/notsure.txt
	@echo " "
	@md5sum art/isthisprogramming.txt art_out/isthisprogramming.txt
	
.PHONY: clean
clean:
	rm -f art_out/*
	rm -f flipper controlsum