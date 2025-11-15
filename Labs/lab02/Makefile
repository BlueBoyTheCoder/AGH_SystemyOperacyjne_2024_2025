CC = gcc
FLAGS = -Wall -std=c17
#DEBUG = -g

#All built files are put in lib directory imitating usr/lib (or other corresponding directories)
client: staticlib
	$(CC) $(FLAGS) -c packages/client.c -o lib/client.o
	$(CC) $(FLAGS) lib/client.o lib/libcollatz.a -o client

staticclient: staticlib
	$(CC) $(FLAGS) -c packages/client.c -o lib/client.o
	$(CC) $(FLAGS) lib/client.o lib/libcollatz.a -o staticclient

sharedclient: sharedlib
	$(CC) $(FLAGS) packages/client.c -lcollatz -L lib  -Wl,-rpath,lib -o sharedclient

dinamicclient: dinamiclib
	$(CC) $(FLAGS) packages/client.c -o dinamicclient -ldl -DDYNAMIC

.PHONY: staticlib
staticlib: clean
	$(CC) $(FLAGS) -c packages/collatz.c -o lib/collatz.o
	ar rcs lib/libcollatz.a lib/collatz.o

.PHONY: sharedlib
sharedlib: clean
	$(CC) $(FLAGS) -fPIC -c packages/collatz.c -o lib/collatz.o
	$(CC) $(FLAGS) -shared -o lib/libcollatz.so lib/collatz.o

.PHONY: dinamiclib
dinamiclib: clean
	$(CC) $(FLAGS) -fPIC -c packages/collatz.c -o lib/collatz.o
	$(CC) $(FLAGS) -shared lib/collatz.o -o lib/libcollatz.so

.PHONY: test
test: staticclient sharedclient dinamicclient
	./staticclient
	./sharedclient
	./dinamicclient

.PHONY: clean
clean:
	rm -f lib/*.o lib/*.a lib/*.so*
	rm -f client staticclient sharedclient dinamicclient