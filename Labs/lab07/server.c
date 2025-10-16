#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define CLIENT_NUMBER 2
#define TEXT_SIZE 256

struct msgbuf {
    long mtype;
    char mtext[TEXT_SIZE];
};

int main(int argc, char **argv) {
    char filepath[] = "/tmp/server";
    int clients[CLIENT_NUMBER];
    int clients_qid[CLIENT_NUMBER];
    int iterator = 0;
    struct msgbuf buff_send;
    struct msgbuf buff_receive;
    const int starting_client_id = 100;


    int fd = open(filepath, O_CREAT | O_RDWR, 0666);
    if (fd == -1) {
        perror("Error creating file for queue");
        exit(1);
    }
    close(fd);


    key_t key = ftok(filepath, 'a');
    if (key == -1) {
        perror("Error generating key");
        exit(1);
    }

    int qid = msgget(key, IPC_CREAT | 0666);
    if (qid == -1) {
        perror("Error when creating server queue");
        exit(1);
    }


    while (1) {
        if (msgrcv(qid, &buff_receive, sizeof(buff_receive.mtext), 0, 0) == -1) {
            perror("Error when receiving message");
            exit(1);
        }

        if (buff_receive.mtype == 1) {
            if (iterator >= CLIENT_NUMBER) {
                printf("Max number of clients!\n");
                continue;
            }

            clients[iterator] = starting_client_id + iterator;
            int client_key = atoi(buff_receive.mtext);
            int client_qid = msgget(client_key, 0666);
            if (client_qid == -1) {
                perror("Error when opening client queue");
                exit(1);
            }

            clients_qid[iterator] = client_qid;
            buff_send.mtype = 1;
            sprintf(buff_send.mtext, "%d", clients[iterator]);

            if (msgsnd(clients_qid[iterator], &buff_send, sizeof(buff_send.mtext), 0) == -1) {
                perror("Error when sending message to client");
                exit(1);
            }

            printf("Connected new client: id = %d\n", clients[iterator]);
            iterator++;

        } else {
            printf("Received message from client %ld: %s", buff_receive.mtype, buff_receive.mtext);

            for(int i=0; i<iterator; i++){
                if(i+starting_client_id != buff_receive.mtype){
                    buff_send.mtype= buff_receive.mtype;
                    strcpy(buff_send.mtext, buff_receive.mtext);

                    msgsnd(clients_qid[i], &buff_send, sizeof(buff_send.mtext), 0);
                }
            }
        }
    }

    return 0;
}
