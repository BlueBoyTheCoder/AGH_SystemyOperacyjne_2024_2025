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


#define CLIENT_NUMBER 128
#define TEXT_SIZE 256

int qid;

struct msgbuf {
    long mtype;
    char mtext[TEXT_SIZE];
  };

void handle(int sig) {
    msgctl(qid,IPC_RMID,NULL);
    exit(0); 
}


int main(int argc, char ** argv){
    char filepath[] = "/tmp/clientXXXXXXXX"; 
    char filepath_server[] = "/tmp/server";
    struct msgbuf buff_send;
    struct msgbuf buff_receive;
    int server_given_id;


    int fd = mkstemp(filepath); 
    if (fd == -1) {
        perror("Error when creating file for ftok");
        exit(1);
    }
    close(fd);

    key_t key = ftok(filepath,'a');
    printf("%d\n",key);

    qid = msgget(key, IPC_CREAT|0666);
    if(qid==-1){
        perror("Error when creating queue");
        exit(1);
    }


    if (signal(SIGINT, handle) == SIG_ERR) {
        perror("Error when setting up signal handler");
        exit(1);
    }


    key_t key_server = ftok(filepath_server,'a');
    int qid_server = msgget(key_server, 0666);
    if(qid_server==-1){
        perror("Error when creating queue");
        exit(1);
    }

    buff_send.mtype=1;
    sprintf(buff_send.mtext,"%i",key);

    if(msgsnd(qid_server, &buff_send, sizeof(buff_send.mtext), 0)==-1){
        perror("error when sending message");
        exit(1);
    }
    
    if(msgrcv(qid, &buff_receive, sizeof(buff_receive.mtext), 0, 0)==-1){
        perror("error when receiving message");
        exit(1);
    }
    else{
        if(buff_receive.mtype==1){
            server_given_id = atoi(buff_receive.mtext);
            printf("Got ID: %i\n",server_given_id);
        }
        else{
            perror("Server did not responded");
            exit(1);
        }
    }

    pid_t pid=fork();

    if(pid==0){
        while(1)
        {
            if(msgrcv(qid, &buff_receive, sizeof(buff_receive.mtext), 0, 0)==-1){
                perror("Error when receiving message");
                exit(1);
            }
            else{
                printf("Received message from client %li throug server: %s",buff_receive.mtype, buff_receive.mtext);
            }
        }
    }
    else {
        while (1)
        {
            if (fgets(buff_send.mtext, sizeof(buff_send.mtext), stdin) != NULL) {
                buff_send.mtype = server_given_id;
    
                if (msgsnd(qid_server, &buff_send, sizeof(buff_send.mtext), 0) == -1) {
                    perror("Error when sending message");
                    exit(1);
                }
            }
        }
    }
    

    return 0;
}






























//#include <stdlib.h>
// #include <stdio.h>  
// #include <string.h>
// #include <sys/types.h>
// #include <unistd.h>
// #include <sys/wait.h>
// #include <mqueue.h>
// #include <fcntl.h>
// #include <time.h>
// #include <stdlib.h>


// int main(int argc, char ** argv){


//     mqd_t mq;
//     mq = mq_open("/server_client_queue", O_WRONLY);
//     if (mq == -1) {
//         perror("errer when openning queue");
//         exit(1);
//     }
//     char buff[64];
//     char key_name[128];
//     key_name[0]="/";

//     srand(time(NULL));
//     int key = rand(); 

//     strcat(key_name,itoa(key));

//     mqd_t mq_client;
//     mq_client = mq_open("/", O_RDWR);
//     if (mq_client == -1) {
//         perror("errer when openning client queue");
//         exit(1);
//     }

//     if(mq_send(mq, key_name, strlen(key_name)+1, 0)==-1){
//         perror("error when sending messange\n");
//         exit(1);
//     }

//     while(1){
//         if (fgets(buff, sizeof(buff), stdin) == NULL) {
//             perror("error when reading from stdin\n");
//             exit(1);
//         }
//         if(strcmp(buff,"\\end\n")==0){
//             break;
//         }
//         if(mq_send(mq, buff, strlen(buff)+1, 0)==-1){
//             perror("error when sending messange\n");
//             exit(1);
//         }
//     }

//     printf("I exit here!\n");


//     return 0;
// }