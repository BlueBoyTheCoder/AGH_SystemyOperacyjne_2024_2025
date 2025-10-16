#include <ncurses.h>
#include <locale.h>
#include <unistd.h>
#include <stdbool.h>
#include "grid.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <signal.h>


char *foreground;
char *background;
char *tmp;


typedef struct {
    int start;
    int step;
} ThreadArgs;


void handle_thread(int sig) {
    //empty handler
}

void handle_main(int sig) {
    endwin(); // End curses mode
	destroy_grid(foreground);
	destroy_grid(background);
	exit(1);
}


void* life_thread(void* arg)
{
	signal(SIGUSR1, handle_thread);
	ThreadArgs* squares = (ThreadArgs*) arg;

	while (true)
	{
		update_grid(foreground, background, squares->start, squares->step);
        pause();
	}
}

int main(int argc, char **argv)
{
	if(argc!=2){
		perror("Wrong number of arguments");
		exit(1);
	}

	signal(SIGINT, handle_main);

	srand(time(NULL));
	setlocale(LC_CTYPE, "");
	initscr(); // Start curses mode


	foreground = create_grid();
	background = create_grid();

	int n=atoi(argv[1]);

	pthread_t *threads=malloc(sizeof(pthread_t)*n);


	init_grid(foreground);

	draw_grid(foreground);
		
	usleep(1000 * 1000);

	ThreadArgs* squares=malloc(sizeof(ThreadArgs)*n);

	for(int i=0; i<n; i++)
	{

		squares[i].start=i;
		squares[i].step=n;


		pthread_create(&threads[i],NULL,life_thread,&squares[i]);
		
	}

	while (true)
	{
		
		draw_grid(foreground);
		
		usleep(1000 * 1000);

		for(int i=0; i<n; i++)
		{
			pthread_kill(threads[i], SIGUSR1);
		}


		// Step simulation

		tmp = foreground;
		foreground = background;
		background = tmp;
	}

	return 0;
}
