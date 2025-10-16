#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

#define TEN_TO_9_POW 1000000000.0

double f(double x){
    return 4/(x*x+1);
}

double rectangles(double x, double dx, long int n){
    double area=0.0;
    for(long int i=0; i<n; i++){
        area+=dx*f(x+dx*i);
    }
    return area;
}

double integral(double dx,int k){
    pid_t pid;
    int fds[k];

    long int n = round(1/dx);

    dx = (double)1/n;

    struct timespec start;
    clock_gettime(CLOCK_REALTIME, &start);

    for(int i=0; i<k; i++){
        int fd[2];
        pipe(fd);
        pid = fork();
        
        if (pid == 0) {
            close(fd[0]); 
            double x=round(n*i/k)*dx;
            long int m=round(n*(i+1)/k) - round(n*i/k);
            double area = rectangles(x,dx,m);
            write(fd[1],&area,sizeof(double));
            exit(0);
        } else {
            close(fd[1]);
            fds[i]=fd[0];
        }
    }
    while (wait(NULL) != -1);

    double integral=0.0;

    for(int i=0; i<k; i++){
        double integral_pom=0.0;
        read(fds[i],&integral_pom,sizeof(double));
        integral+=integral_pom;
    }

    struct timespec stop;
    clock_gettime(CLOCK_REALTIME, &stop);
    double time = stop.tv_sec-start.tv_sec + (stop.tv_nsec-start.tv_nsec)/TEN_TO_9_POW;
    printf("Wynik dla liczby procesów k=%i: %f. Uzyskano w czasie t=%f\n", k, integral, time);
    
    return integral;
}



int main(int argc, char* argv[]){

    if(argc!=3){
        perror("wrong number of args");
        return -1;
    }
    double dx = atof(argv[1]);
    int k = atoi(argv[2]);

    for(int i=1; i<k+1; i++){
        integral(dx,i);
    }
    
    return 0;
}