#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>

int main(){

    int server_socket;

    server_socket = socket(AF_INET,SOCK_STREAM,0);
    if(server_socket < 0){
        printf("Socket creation failed(%d)\n",server_socket);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = 8080;
    server_address.sin_addr.s_addr = INADDR_ANY;
    
    struct sockaddr *server_pointer = (struct sockaddr*) &server_address;

    int binding = bind(server_socket,server_pointer, sizeof(server_address));
    if(binding < 0){
        printf("Binding failed for some reason (%d)\n",binding);
        exit(EXIT_FAILURE);
    }

    int listening = listen(server_socket,5);
    if(listening < 0){
        printf("The server is deaf (%d)\n",listening);
        exit(EXIT_FAILURE);
    }

    int client_socket = accept(server_socket,NULL,NULL);
    if(client_socket < 0){
        printf("Connection to client failed (%d)\n",client_socket);
        exit(EXIT_FAILURE);
    }

    char msg[256] = "What up nigga";
    send(client_socket,msg,sizeof(msg),0);

    close(client_socket);
    close(server_socket);
    return 0;
}