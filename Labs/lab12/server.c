// Compile with: gcc server.c -o server -lpthread
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <signal.h>
#include <pthread.h>
#include <time.h>

#define CLIENTS 3
#define NAME_LEN 4

int server_fd;

typedef struct {
    struct  sockaddr_in addr;
    char name[NAME_LEN+1];
    time_t last_alive;  
    int active;
} Client;

Client clients[CLIENTS];

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void handle_sigint(int sig) {
    printf("Caught signal %d\n", sig);
    if (server_fd != -1) close(server_fd);
    exit(0);
}

int find_client_by_name(char *name){
    for(int i=0; i<CLIENTS; i++){
        if(clients[i].active && strcmp(clients[i].name,name)==0){
            return i;
        }
    }
    return -1;
}

int find_client_by_addr(struct sockaddr_in *addr){
    for(int i=0; i<CLIENTS; i++){
        if(clients[i].active && clients[i].addr.sin_port==addr->sin_port &&
            clients[i].addr.sin_addr.s_addr==addr->sin_addr.s_addr){
            return i;
        }
    }
    return -1;
}

int add_client(struct sockaddr_in *addr, char *name) {
    for (int i = 0; i < CLIENTS; i++) {
        if (clients[i].active == 0) {
            clients[i].active=1;
            clients[i].addr=*addr;
            clients[i].last_alive=time(NULL);
            strcpy(clients[i].name,name);
            return i;
        }
    }
    return -1;
}

int pop_client(int ind) {
    clients[ind].active=0;
    return 0;
}

void *ping_clients(void *arg) {
    while (1) {
        sleep(5);
        time_t now = time(NULL);
        pthread_mutex_lock(&lock);
        for (int i = 0; i < CLIENTS; i++) {
            if (clients[i].active) {
                sendto(server_fd, "PING", 4, 0, (struct sockaddr *)&clients[i].addr,sizeof(clients[i].addr));
                printf("PING SENT\n");
                if (difftime(now, clients[i].last_alive) > 10) {
                    printf("Client %s not responding. Removing.\n", clients[i].name);
                    pop_client(i);
                }
            }
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}


int main(int argc, char **argv) {
    if (argc != 2) {
        perror("Wrong number of args. Needed 1\n");
        exit(1);
    }
    signal(SIGINT, handle_sigint);
    int port = atoi(argv[1]);

    server_fd = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    printf("Server listening on port %d...\n", port);


    pthread_t ping_thread;
    pthread_create(&ping_thread, NULL, ping_clients, NULL);


    while (1) {
        char buffer[1024]={0};

        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        recvfrom(server_fd, buffer, sizeof(buffer),0,(struct sockaddr*)&client_addr, &addr_len);

        pthread_mutex_lock(&lock);
        int ind = find_client_by_addr(&client_addr);

        if(ind==-1 && strncmp(buffer, "HELLO", 5)==0){
            char * name = buffer +6;
            if(add_client(&client_addr, name)!=-1){
                sendto(server_fd, "START", 5, 0, (struct sockaddr *)&client_addr, addr_len);
                printf("Client %s connected\n", name);
            }
            else{
                sendto(server_fd, "STOP", 4, 0, (struct sockaddr *)&client_addr, addr_len);
                printf("Client %s not connected\n", name);
            }
        }
        else if(ind!=-1){
            if (strncmp(buffer, "LIST", 4) == 0) {
                char list_buf[1024] = "ACTIVE CLIENTS:\n";
                for (int i = 0; i < CLIENTS; i++) {
                    if (clients[i].active) {
                        strcat(list_buf, clients[i].name);
                        strcat(list_buf, "\n");
                    }
                }
                sendto(server_fd, list_buf, strlen(list_buf), 0, (struct sockaddr *)&client_addr, addr_len);
                printf("LIST DONE\n");

            } else if (strncmp(buffer, "2ALL", 4) == 0) {
                char date_str[20];
                time_t now = time(NULL);
                strftime(date_str, sizeof(date_str), "%Y-%m-%d %H:%M:%S", localtime(&now));
                char message[1024];
                snprintf(message, sizeof(message), "[%s] %s: %s", date_str, clients[ind].name, buffer + 5);


                for (int i = 0; i < CLIENTS; i++) {
                    if (clients[i].active && i!=ind) {
                        sendto(server_fd, message, strlen(message), 0, (struct sockaddr *)&clients[i].addr, sizeof(clients[i].addr));

                    }
                }

                printf("2ALL DONE\n");

            } else if (strncmp(buffer, "2ONE", 4) == 0) {
                char target[5];
                memcpy(target, buffer + 5, 4);
                target[4] = '\0';
                char date_str[20];
                time_t now = time(NULL);
                strftime(date_str, sizeof(date_str), "%Y-%m-%d %H:%M:%S", localtime(&now));
                char message[1024];
                snprintf(message, sizeof(message), "[%s] %s: %s", date_str, clients[ind].name, buffer + 10);
                int target_ind = find_client_by_name(target);

                if (target_ind!=-1) {
                    sendto(server_fd, message, strlen(message), 0,
                        (struct sockaddr *)&clients[target_ind].addr, sizeof(clients[target_ind].addr));
                }
                printf("2ONE DONE\n");

            } else if (strncmp(buffer, "STOP", 4) == 0) {
                sendto(server_fd, "STOP", 4, 0, (struct sockaddr *)&client_addr, addr_len);
                sleep(1);
                pop_client(ind);
                printf("STOP DONE\n");

            } else if (strncmp(buffer, "ALIVE", 5) == 0) {
                if (clients[ind].active) {
                    clients[ind].last_alive = time(NULL);
                }
                printf("ALIVE DONE\n");
            }
        }
    
    pthread_mutex_unlock(&lock);
}
    return 0;
}
