#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <time.h>
#include <signal.h>
#include <pthread.h>

#define CLIENTS 3
#define NAME_LEN 4

int server_fd;
int *client_fds;
char (*client_names)[NAME_LEN + 1];
time_t client_last_alive[CLIENTS];
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void handle_sigint(int sig) {
    printf("Caught signal %d\n", sig);
    if (server_fd != -1) close(server_fd);
    if (client_fds != NULL) {
        for (int i = 0; i < CLIENTS; i++) {
            if (client_fds[i] != 0){
                write(client_fds[i],"STOP", 4);
                close(client_fds[i]);
            }
        }
    }
    exit(0);
}

int add_client(int client_fd, char *name) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < CLIENTS; i++) {
        if (client_fds[i] == 0) {
            client_fds[i] = client_fd;
            strcpy(client_names[i], name);
            client_last_alive[i] = time(NULL);
            pthread_mutex_unlock(&lock);
            return 0;
        }
    }
    pthread_mutex_unlock(&lock);
    return -1;
}

int pop_client(int client_fd) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < CLIENTS; i++) {
        if (client_fds[i] == client_fd) {
            close(client_fds[i]);
            client_fds[i] = 0;
            memset(client_names[i], 0, NAME_LEN + 1);
            pthread_mutex_unlock(&lock);
            return 0;
        }
    }
    pthread_mutex_unlock(&lock);
    return -1;
}

void *ping_clients(void *arg) {
    while (1) {
        sleep(5);
        time_t now = time(NULL);
        pthread_mutex_lock(&lock);
        for (int i = 0; i < CLIENTS; i++) {
            if (client_fds[i] != 0) {
                write(client_fds[i], "PING", 4);
                printf("PING SENT\n");
                if (difftime(now, client_last_alive[i]) > 10) {
                    printf("Client %s not responding. Removing.\n", client_names[i]);
                    pop_client(client_fds[i]);
                }
            }
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void *client_handler(void *arg) {
    int client_fd = *(int *)arg;
    char name[NAME_LEN + 1];
    read(client_fd, name, sizeof(name));

    if (add_client(client_fd, name) == -1) {
        write(client_fd,"STOP", 4);
        printf("Client not added.\n");
        close(client_fd);
        return NULL;
    }
    else{
        write(client_fd,"START", 5);
        printf("Client connected: %s\n", name);
    }

    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (read(client_fd, buffer, sizeof(buffer)) <= 0){
            break;
        }

        if (strncmp(buffer, "LIST", 4) == 0) {
            char list_buf[1024] = "ACTIVE CLIENTS:\n";
            pthread_mutex_lock(&lock);
            for (int i = 0; i < CLIENTS; i++) {
                if (client_fds[i] != 0) {
                    strcat(list_buf, client_names[i]);
                    strcat(list_buf, "\n");
                }
            }
            pthread_mutex_unlock(&lock);
            write(client_fd, list_buf, strlen(list_buf));
            printf("LIST DONE\n");

        } else if (strncmp(buffer, "2ALL", 4) == 0) {
            char date_str[20];
            time_t now = time(NULL);
            strftime(date_str, sizeof(date_str), "%Y-%m-%d %H:%M:%S", localtime(&now));
            char message[1024];
            snprintf(message, sizeof(message), "[%s] %s: %s", date_str, name, buffer + 5);

            pthread_mutex_lock(&lock);

            for (int i = 0; i < CLIENTS; i++) {
                if (client_fds[i] != 0 && client_fds[i] != client_fd) {
                    write(client_fds[i], message, strlen(message));
                }
            }

            printf("2ALL DONE\n");
            pthread_mutex_unlock(&lock);

        } else if (strncmp(buffer, "2ONE", 4) == 0) {
            char target[5];
            memcpy(target, buffer + 5, 4);
            target[4] = '\0';
            char date_str[20];
            time_t now = time(NULL);
            strftime(date_str, sizeof(date_str), "%Y-%m-%d %H:%M:%S", localtime(&now));
            char message[1024];
            snprintf(message, sizeof(message), "[%s] %s: %s", date_str, name, buffer + 10);

            pthread_mutex_lock(&lock);

            for (int i = 0; i < CLIENTS; i++) {
                if (client_fds[i] != 0 && strcmp(client_names[i], target) == 0) {
                    write(client_fds[i], message, strlen(message));
                    break;
                }
            }
            printf("2ONE DONE\n");
            pthread_mutex_unlock(&lock);

        } else if (strncmp(buffer, "STOP", 4) == 0) {
            write(client_fd, "STOP", 4);
            sleep(1);
            pop_client(client_fd);
            printf("STOP DONE\n");
            break;

        } else if (strncmp(buffer, "ALIVE", 5) == 0) {
            pthread_mutex_lock(&lock);
            
            for (int i = 0; i < CLIENTS; i++) {
                if (client_fds[i] == client_fd) {
                    client_last_alive[i] = time(NULL);
                    break;
                }
            }
            printf("ALIVE DONE\n");
            pthread_mutex_unlock(&lock);
        }
    }
    pop_client(client_fd);
    return NULL;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(1);
    }
    signal(SIGINT, handle_sigint);
    int port = atoi(argv[1]);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_fd, CLIENTS);
    printf("Server listening on port %d...\n", port);

    client_fds=malloc(CLIENTS * sizeof(int));
    memset(client_fds, 0, CLIENTS * sizeof(int));

    client_names=malloc(CLIENTS * (NAME_LEN + 1));
    memset(client_names, 0, CLIENTS * (NAME_LEN + 1));

    pthread_t ping_thread;
    pthread_create(&ping_thread, NULL, ping_clients, NULL);

    while (1) {
        int *client_fd = malloc(sizeof(int));
        *client_fd = accept(server_fd, NULL, NULL);
        pthread_t thread;
        pthread_create(&thread, NULL, client_handler, client_fd);
        pthread_detach(thread);
    }

    return 0;
}
