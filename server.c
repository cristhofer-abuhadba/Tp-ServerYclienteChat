#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#define PORT 8080

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    char buffer[1024];
    pid_t childpid;

 
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket fallo");
        exit(EXIT_FAILURE);
    }


    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

   
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind fallo");
        exit(EXIT_FAILURE);
    }

   
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Esperando la conecion");

 
    if ((new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Cliente conectado\n");

  
    if ((childpid = fork()) == 0) {
   
        while (1) {
            memset(buffer, 0, sizeof(buffer));
            int valread = read(new_socket, buffer, sizeof(buffer) - 1);
            if (valread <= 0) {
                printf("Cliente desconectado");
                break;
            }
            printf("Cliente: %s", buffer);
        }
        close(new_socket);
        exit(0);
    } else {
    
        while (1) {
            char msg[1024];
            memset(msg, 0, sizeof(msg));
            fgets(msg, sizeof(msg), stdin);
            send(new_socket, msg, strlen(msg), 0);
        }
    }

    close(server_fd);
    return 0;
}
