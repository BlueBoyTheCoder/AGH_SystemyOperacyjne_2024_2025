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


#define PRINT_LENGTH 10
#define QUEUE_LENGTH 5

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
    if(argc!=2){
        perror("Wrong number of arguments");
        exit(1);
    }
    printf("Server started!\n");
    int printer_number=atoi(argv[1]); //M
    int printer_iterator=0;

    system("touch /tmp/queue");
    key_t key_queue = ftok("/tmp/queue", 'b');
    int shmid = shmget(key_queue, sizeof(struct queue), IPC_CREAT | 0666);
    struct queue* queue = (struct queue *)shmat(shmid, NULL, 0);
    qinit(queue);

    
    system("touch /tmp/printer");
    key_t semkey_printer = ftok("/tmp/printer",'b');
    int semid_printer = semget(semkey_printer, 1, IPC_CREAT | 0666);
    union semun arg;
    arg.val=printer_number;
    semctl(semid_printer, 0, SETVAL, arg);


    system("touch /tmp/queue");
    key_t semkey_queue = ftok("/tmp/queue",'b');
    int semid_queue = semget(semkey_queue, 1, IPC_CREAT | 0666);
    arg.val=QUEUE_LENGTH;
    semctl(semid_queue, 0, SETVAL, arg);


    system("touch /tmp/update");
    key_t semkey_update = ftok("/tmp/update",'b');
    int semid_update = semget(semkey_update, 1, IPC_CREAT | 0666);
    arg.val=1;
    semctl(semid_update, 0, SETVAL, arg);


    struct sembuf sops[1];
    sops[0].sem_num=0;
    sops[0].sem_op=1;
    sops[0].sem_flg=0;



    char text[PRINT_LENGTH+1];

    while(1){
        //sleep(1);
        sops[0].sem_op=-1;
        semop(semid_update, sops, 1);
        int res = qpop(queue,text);
        sops[0].sem_op=1;
        semop(semid_update, sops, 1);
        if(res!=-1){
            sops[0].sem_op=-1;
            semop(semid_printer, sops, 1);
            sops[0].sem_op=1;
            semop(semid_queue, sops, 1);

            if(fork()==0){

                char local_text[PRINT_LENGTH+1];
                strcpy(local_text, text);  // Make a private copy
                print(local_text, printer_iterator);
                sops[0].sem_op = 1;
                semop(semid_printer, sops, 1);
                exit(0);
            }
            printer_iterator = (printer_iterator + 1) % printer_number;
        }
    }

    
    return 0;
}
