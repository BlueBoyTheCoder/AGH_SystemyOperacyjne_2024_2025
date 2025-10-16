#include <stdlib.h>
#include <stdio.h>  
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>


int parent_child(int n){
    pid_t pid;
    for(int i=0; i<n; i++){
        pid = fork();
        if(pid==0){
            printf("PARENT PID (PPID): %d | PID: %d\n",(int)getppid(),(int)getpid());
            exit(0);
        } 
        else{
            wait(&pid);
        }
    }

    printf("argv[1]: %i\n", n);

    return 0;
}


int main(int argc, char *argv[]){
    if(argc!=2){
        printf("Wrong number of arguments(1). Given: %i\n", argc-1);
        return -1;
    }
    parent_child(atoi(argv[1]));
    return 0;
}