#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <signal.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <time.h>


#define PRINT_LENGTH 10
#define QUEUE_LENGTH 5



struct queue {
    char queue[QUEUE_LENGTH][PRINT_LENGTH+1];
    int ind;
    int length;
};


int qinit(struct queue *queue){
    queue->ind=0;
    queue->length=0;
    return 1;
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
        queue->length--;
        queue->ind=(queue->ind+1)%QUEUE_LENGTH;
        if(queue->length==QUEUE_LENGTH-1){
            return 0;
        }
        return 1;
    }
}

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
    struct seminfo *__buf;
};


void random_string(char *str, int length) {
    static const char chars[] = "abcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < length; i++) {
        int ind = rand() % 26;
        str[i] = chars[ind];
    }
    str[length] = '\0';
}



int main(int argc, char ** argv){
    if(argc!=2){
        perror("Wrong number of arguments");
        exit(1);
    }
    int user_id=atoi(argv[1]); 

    srand(time(NULL) ^ (getpid() << 16));

    key_t key_queue = ftok("/tmp/queue", 'b');
    int shmid = shmget(key_queue, sizeof(struct queue), 0666);
    struct queue* queue = (struct queue *)shmat(shmid, NULL, 0);

    key_t semkey_update = ftok("/tmp/update",'b');
    int semid_update = semget(semkey_update, 1, 0666);


    
    char text[PRINT_LENGTH+1];


    key_t semkey_queue = ftok("/tmp/queue",'b');
    int semid_queue = semget(semkey_queue, 1, 0666);

    struct sembuf sops[1];
    sops[0].sem_num=0;
    sops[0].sem_op=-1;
    sops[0].sem_flg=0;

    while(1){
        sleep(rand()%20+1);
        random_string(text,10);
        printf("Message \"%s\" created by user %i\n", text, user_id); 
        text[strcspn(text, "\n")] = '\0';
        if (strlen(text)==PRINT_LENGTH){
            sops[0].sem_op=-1;
            semop(semid_queue, sops, 1);
            sops[0].sem_op=-1;
            semop(semid_update, sops, 1);
            qadd(queue,text);
            sops[0].sem_op=1;
            semop(semid_update, sops, 1);
            printf("Message \"%s\" sent\n", text); 
        }
    }
            

    return 0;
}
