#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>


int main(int argc, char* argv[]){

    if(argc!=3){
        perror("Got wrong number of arguments\n");
        return -1;
    }

    mkfifo("args", S_IWUSR | S_IRUSR | S_IRGRP | S_IROTH);
    mkfifo("res", S_IWUSR | S_IRUSR | S_IRGRP | S_IROTH);

    int fd = open("args", O_RDWR);
    int fd2 = open("res", O_RDWR);

    double arg1 = atof(argv[1]);
    double arg2 = atof(argv[2]);
    write(fd,&arg1,sizeof(double));
    write(fd,&arg2,sizeof(double));

    pid_t pid = fork();
    if(pid==0){
        printf("(FRONT) Wrote 2 arguments in pipeline: %f %f\n",arg1,arg2);
        if(execl("./integral_back","integral_back",NULL)==-1){
            perror("error in execl occured");
            return -1;
        }
    }
    else{
        wait(NULL);
        double result=0.0;
        read(fd2,&result,sizeof(double));
        close(fd2);
        printf("(FRONT) Read result from pipeline: %f\n",result);
    }
    close(fd);
    close(fd2);
    
    return 0;
}