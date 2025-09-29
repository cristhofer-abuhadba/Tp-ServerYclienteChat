#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>
#define PORT 8080

int main() {
    int client_fd;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    pid_t childpid;

   
    if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Error al crear socket\n");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

  
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("Direccion invalida\n");
        return -1;
    }


    if (connect(client_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error en la conexion\n");
        return -1;
    }

    printf("Conectado al servidor\n");

   
    if ((childpid = fork()) == 0) {
        
        while (1) {
            memset(buffer, 0, sizeof(buffer));
            int valread = read(client_fd, buffer, sizeof(buffer) - 1);
            if (valread <= 0) {
                printf("Servidor desconectado\n");
                break;
            }
            printf("Servidor: %s", buffer);
        }
        close(client_fd);
        exit(0);
    } else {
     
        while (1) {
            char msg[1024];
            memset(msg, 0, sizeof(msg));
            fgets(msg, sizeof(msg), stdin); 
            send(client_fd, msg, strlen(msg), 0);
        }
    }

    close(client_fd);
    return 0;
}
