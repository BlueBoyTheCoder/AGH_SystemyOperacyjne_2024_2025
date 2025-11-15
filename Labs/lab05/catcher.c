#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>

volatile int alter_request_num=0;
volatile int mode=0;

void handle_sigint(int signum){
    printf("Wciśnięto CTRL+C\n");
}

void handle(int signum, siginfo_t *info, void *context){
    printf("CATCHER: got SIGUSR1 signal\n");
    int pid = info->si_pid;
    int value = info->si_status;

    alter_request_num+=1;
    mode=value;

    kill(pid,SIGUSR1);
}

int main(int argc, char *argv[]){
    printf("CATCHER: PID - %i\n",getpid());

    struct sigaction action;

    action.sa_flags = SA_SIGINFO;
    action.sa_sigaction = &handle;

    if (sigaction(SIGUSR1, &action, NULL) == -1) {
            perror("CATCHER: main: error during sigaction");
            return -1;
    }

    sigset_t mask_2;
    sigemptyset(&mask_2);
    sigaddset(&mask_2, SIGINT);

    sigset_t mask_2_unblock;
    sigemptyset(&mask_2_unblock);
    sigaddset(&mask_2_unblock, SIGINT);

    while(1)
    {
        switch(mode){
            case 0:
            {
                sleep(1);
                break;
            }
            case 1:
            {
                printf("Number of demands: %i\n",alter_request_num);
                mode=0;
                break;
            }
            case 2:
            {
                int i=0;
                while(mode==2){
                    printf("%i\n",i);
                    i+=1;
                    sleep(1);
                }
                break;
            }
            case 3:
            {
                if (sigprocmask(SIG_BLOCK, &mask_2, NULL) == -1) {
                    perror("CATCHER: main: error during sigprocmask");
                    return -2;
                }
                printf("CATCHER: ctrl C blocked\n");
                mode=0;
                break;
            }
            case 4:
            {
                signal(SIGINT, handle_sigint);
                printf("CATCHER: new reaction to ctrl C\n");
                
                if (sigprocmask(SIG_UNBLOCK, &mask_2_unblock, NULL) == -1) {
                    perror("CATCHER: main: error during sigprocmask\n");
                    return -2;
                }
                printf("CATCHER: ctrl C unblocked\n");
                mode=0;
                break;
            }
            case 5:
            {
                printf("CATCHER: my work ends here\n");
                mode=0;
                return 0;
            }
            default:
            {
                mode=0;
                break;
            }
        }
    }

    return -3;
}