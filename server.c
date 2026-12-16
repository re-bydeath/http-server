#include "server.h"
#include "parser.h"
Server Initialise(int type,int tcp,int protocol,int port,int connection_limit,u_long ip, void(*starter)(Server *current)){
    Server current;
    current.type = type;
    current.tcp = tcp;
    current.protocol = protocol;
    current.port = port;
    current.connection_limit = connection_limit;
    current.ip = ip;

    current.server_address.sin_family = type;
    current.server_address.sin_port = htons(port);
    current.server_address.sin_addr.s_addr = htonl(ip);

    current.server_socket = socket(type,tcp,protocol);
    
    if(current.server_socket < 0){
        printf("Server creation failed (%d)\n",current.server_socket);
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    int reuse = setsockopt(current.server_socket,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));
    if(reuse < 0){
        printf("setsocket(SO_REUSEADDR) failed (%d)\n",reuse);
        exit(EXIT_FAILURE);
    }

    struct sockaddr *server_pointer = (struct sockaddr*) &current.server_address;
    int binding = bind(current.server_socket,server_pointer,sizeof(current.server_address));
    if(binding < 0){
        printf("Binding failed for some reason (%d)\n",binding);
        exit(EXIT_FAILURE);
    }

    int listening = listen(current.server_socket,current.connection_limit);
    if(listening < 0){
        printf("Server is dead (%d)\n",listening);
    }

    current.starter = starter;
    return current;
    
}
void starter(Server *current){

    while(1){
    printf("Waiting for clients\n");

    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);

    int client_socket = accept(current->server_socket,(struct sockaddr*)&client_address,&client_len);
    if(client_socket < 0){
        printf("Connection to client failed (%d)\n",client_socket);
        continue;
    }

    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET,&client_address.sin_addr, client_ip,sizeof(client_ip));
    int client_port = ntohs(client_address.sin_port);

    printf("connection from %s:%d\n",client_ip,client_port);

    char buffer[4096];
    ssize_t Dataread = read(client_socket,buffer,sizeof(buffer) - 1);
    if(Dataread > 0){
        
        httpreq req;
        req.body = NULL;
        int parsed = parse(buffer,Dataread,&req);
        if(parsed == 1){
            printf("method : %s\nurl : %s\nVersion : %s\n",req.method,req.url,req.version);
            if(req.body != NULL){
                printf("content-length : %zd\n", req.content);
                printf("body : %s\n",req.body);
            }
        }else{
            perror("Invalid request");
            continue;
        }

        char *response =
        "HTTP/1.1 200 OK\r\n"
        "Content-type : text/plain\r\n"
        "Content-length : 14\r\n"
        "Connection : close\r\n"
        "\r\n"
        "What up nigga\n";

        write(client_socket,response,strlen(response));
    }else{
        printf("No data read");
    }
    close(client_socket);
    }

}