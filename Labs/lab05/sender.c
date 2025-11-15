#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>


void end_program(){
    printf("SENDER: my work ends here\n");
    exit(EXIT_SUCCESS);
}

int main(int argc, char *argv[]){
    printf("SENDER: my work starts here\n");
    if(argc!=3){
        perror("Got wrong number of arguments (!=2)\n");
        return -1;
    }

    signal(SIGUSR1,end_program);

    sigset_t mask;
    sigfillset(&mask);
    sigdelset(&mask, SIGUSR1);

    int pid = atoi(argv[1]);
    sigval_t sigval;
    sigval.sival_int=atoi(argv[2]);

    sigqueue(pid, SIGUSR1, sigval);

    sigsuspend(&mask);
    
    return -1;
}