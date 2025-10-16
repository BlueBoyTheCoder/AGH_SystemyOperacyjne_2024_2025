#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

double f(double x){
    return 4/(x*x+1);
}

double rectangles(double x, double dx, int n){
    double area=0.0;
    for(int i=0; i<n; i++){
        area+=dx*f(x+dx*i);
    }
    return area;
}

int main(int argc, char* argv[]){

    int fd = open("args",O_RDONLY);
    int fd2 = open("res",O_WRONLY);

    double left;
    double right;
    read(fd,&left,sizeof(double));
    read(fd,&right,sizeof(double));

    printf("(BACK) Read 2 arguments from pipeline: %f %f\n",left, right);
    double dx = 0.000001;
    double result = rectangles(left,dx,(int)((right-left)/dx));

    write(fd2,&result,sizeof(double));
    printf("(BACK) Wrote result to pipeline: %f\n",result);

    close(fd);
    close(fd2);

    return 0;
}