#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define NAME_LEN 4

int server_fd;
struct sockaddr_in server_addr;

void handle_sigint(int sig) {
    sendto(server_fd, "STOP", 4, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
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

    server_fd = socket(AF_INET, SOCK_DGRAM, 0);

    
    //memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    char starting_message[16];
    snprintf(starting_message, sizeof(starting_message),"HELLO %s", name);
    sendto(server_fd, starting_message, strlen(starting_message), 0,
        (struct sockaddr *)&server_addr, sizeof(server_addr));

    char buffer[1024] = {0};
    socklen_t addr_len = sizeof(server_addr);
    recvfrom(server_fd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server_addr, &addr_len);

    if(strncmp(buffer,"START",5)==0){
        printf("START\n");
    }
    else{
        close(server_fd);
        return 0;
    }

    if (fork() != 0) {
        while (1) {
            
            memset(buffer, 0, sizeof(buffer));
            recvfrom(server_fd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server_addr, &addr_len);

            if(strncmp(buffer,ping,4)==0){
                sendto(server_fd, "ALIVE", 5, 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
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
                sendto(server_fd, input, strlen(input), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
                if(strncmp(input,stop,4)==0){
                    close(server_fd);
                    return 0;
                }
            }
        }
    }

    return 0;
}
