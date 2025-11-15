#include <stdio.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
#include <bits/types/sigset_t.h>
#include <asm-generic/signal-defs.h>

void handle(int signum){
    printf("Got SIGUSR1 signal\n");
}

int sig_react(char *setting){
    if(strcmp(setting,"none")==0)
        signal(SIGUSR1, SIG_DFL);
    else if(strcmp(setting,"ignore")==0)
        signal(SIGUSR1, SIG_IGN);
    else if(strcmp(setting,"handler")==0)
        signal(SIGUSR1, handle);
    else if(strcmp(setting,"mask")==0){
        sigset_t newmask;
        sigset_t oldmask;
        sigemptyset(&newmask);
        sigaddset(&newmask, SIGUSR1); 
        if(sigprocmask(SIG_BLOCK, &newmask, &oldmask)<0)
            perror("Adding mask ended with failure");
    }

    return 0;
}

int sig_react_mask(char *setting){
    if(strcmp(setting,"mask")!=0)
        return -1;

    sigset_t set;
    sigpending(&set);
    printf("Is SIGUSR1 pending: %i\n", sigismember(&set, SIGUSR1));
    if(raise(SIGUSR1)!=0)
        perror("Signal could not be sent\n");
    else
        printf("Signal sent\n");
    
    sigpending(&set);
    printf("Is SIGUSR1 pending: %i\n", sigismember(&set, SIGUSR1));

    return 0;
}

int main(int argc, char *argv[]){
    if(argc != 2){
        perror("Wrong number of arguments\n");
        return -1;
    }

    sig_react(argv[1]);

    if(strcmp(argv[1],"mask")==0)
        sig_react_mask(argv[1]);
    else
        raise(SIGUSR1);

    return 0;
}