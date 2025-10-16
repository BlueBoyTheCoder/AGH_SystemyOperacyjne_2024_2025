#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define NAME_LEN 4

int server_fd;

void handle_sigint(int sig) {
    close(server_fd);
    exit(0);
}


int main(int argc, char ** argv) {
    if(argc != 3){
        perror("Wrong number of args. Needed 2");
        exit(0);
    }

    signal(SIGINT, handle_sigint);

    int port = atoi(argv[1]);
    char *name = argv[2];
    if(strlen(name)!=NAME_LEN){
        perror("Wrong name length");
        exit(0);
    }

    char * ping = "PING";
    char * stop = "STOP";

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    connect(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));


    write(server_fd, name, strlen(name));
    if (fork() != 0) {
        while (1) {
            char buffer[1024] = {0};
            read(server_fd, buffer, sizeof(buffer));
            if(strncmp(buffer,ping,4)==0){
                write(server_fd, "ALIVE", 5);
            }
            else if(strncmp(buffer,stop,4)==0){
                close(server_fd);
                return 0;
            }
            else{
                printf("%s\n", buffer);
            }
        }
    } else {
        char input[1024];
        while (1) {
            if (fgets(input, sizeof(input), stdin) != NULL) {
                write(server_fd, input, strlen(input));
                if(strncmp(input,stop,4)==0){
                    close(server_fd);
                    return 0;
                }
            }
        }
    }

    return 0;
}
