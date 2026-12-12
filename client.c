#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>

int main(){
    
    int client_socket;

    client_socket = socket(AF_INET,SOCK_STREAM,0);

    if(client_socket < 0){
        printf("Socket creation failed (%d)\n",client_socket);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in client_address;
    client_address.sin_family = AF_INET;
    client_address.sin_port = 8080;
    client_address.sin_addr.s_addr = INADDR_ANY;

    struct sockaddr *client_pointer = (struct sockaddr*) &client_address;
    int connection = connect(client_socket,client_pointer,sizeof(client_address));
    
    if(connection < 0){
        printf("Connection with server failed (%d)\n",connection);
        exit(EXIT_FAILURE);
    }

    char response[256];
    recv(client_socket,response,sizeof(response),0);

    printf("server said : %s\n",response);

    close(client_socket);
    return 0;

    
}