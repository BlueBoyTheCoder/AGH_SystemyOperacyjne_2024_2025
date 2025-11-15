#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/wait.h>


#define PRINT_LENGTH 10
#define QUEUE_LENGTH 10
#define CLIENT_DIGITS 3

struct msgbuf {
    long mtype;
    char mtext[PRINT_LENGTH+1];
};


struct queue {
    char queue[QUEUE_LENGTH][PRINT_LENGTH+1];
    int ind;
    int length;
};

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
    struct seminfo *__buf;
};

void print(char *text, int printer){
    printf("[printer %i] START\n",printer);
    for(int i=0; i<strlen(text); i++)
    {
        sleep(1);
        printf("[printer %i] %c\n",printer,text[i]);
    }
    printf("[printer %i] END\n",printer);
}

void qinit(struct queue *queue){
    queue->ind = 0;
    queue->length = 0;
}

int qadd(struct queue *queue, char *text){
    if(queue->length==QUEUE_LENGTH){
        return -1;
    }
    else{
        strcpy(queue->queue[(queue->ind+queue->length)%QUEUE_LENGTH],text);
        queue->length++;
        return 1;
    }
}

int qpop(struct queue *queue, char *text){
    if(queue->length==0){
        return -1;
    }
    else{
        strcpy(text,queue->queue[queue->ind]);
        queue->ind=(queue->ind+1)%QUEUE_LENGTH;
        queue->length--;
        return 1;
    }
}

int main(int argc, char **argv) {
    if(argc!=3){
        perror("Wrong number of arguments");
        exit(1);
    }
    int client_number=atoi(argv[1]); //N
    //int printer_number=atoi(argv[2]); //M
    sleep(1);
    if(fork()==0){
        execl("./server","server",argv[2],NULL);
        exit(0);
    }
    sleep(2);
    for(int i=0; i<client_number; i++){
        if(fork()==0){
            char arg[PRINT_LENGTH+1];
            sprintf(arg,"%i",i);
            execl("./user","user",arg,NULL);
            exit(0);
        }
    }

    while (1) wait(NULL);

    return 0;
}