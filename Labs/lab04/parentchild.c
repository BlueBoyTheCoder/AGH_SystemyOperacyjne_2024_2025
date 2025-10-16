#include <stdio.h>  
#include <unistd.h>
#include <sys/wait.h>

int global=0;

int parent_child(char * name, char * arg){
    pid_t pid;

    printf("Program name: %s\n", name);

    int local=0;
    pid = fork();
    if(pid==0){
        printf("child process\n");
        global+=1;
        local+=1;
        printf("child pid = %d, parent pid = %d\n", (int)getpid(), (int)getppid());
        printf("child's local = %d, child's global = %d\n", local, global);

        return execl("/bin/ls","ls",arg, NULL);
    } 
    else{
        int statloc;
        wait(&statloc);
        printf("parent process\n");
        printf("Parent pid: %i, child pid: %i\n", (int)getpid(), pid);
        printf("Child exit code: %d\n", statloc);
        printf("Parent's local = %d, parent's global = %d\n", local, global);
        
        return statloc;
    }
}


int main(int argc, char *argv[]){
    if(argc!=2){
        printf("Wrong number of arguments(1). Given: %i\n", argc-1);
        return -1;
    }
    parent_child(argv[0], argv[1]);
    return 0;
}