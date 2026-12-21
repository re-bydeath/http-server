#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<sys/stat.h>
#include<string.h>
#include "server.h"
#include "response.h"
#include<unistd.h>

// This sets the parameters for socket creation and creates the server socket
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

    // creating the socket
    current.server_socket = socket(type,tcp,protocol);
    
    if(current.server_socket < 0){
        printf("Server creation failed (%d)\n",current.server_socket);
        exit(EXIT_FAILURE);
    }

    // make it resusable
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


int parse(char *buffer,size_t length, httpreq *req){
    
    buffer[length] = '\0';
    char *first_line = strstr(buffer,"\r\n");
    if(first_line == NULL){
        return -2;
    }

    char *first_space = memchr(buffer,' ',(size_t)(buffer - first_line));
    if(first_space == NULL){return -1;}

    char *url_start = first_space + 1;
    char *second_space = memchr(url_start,' ',(size_t)(first_line - url_start));
    if(second_space == NULL){return -1;}

    size_t url_len = (size_t)(second_space - url_start);
    if(url_len >= sizeof(req->url)){
        return -2;
    }
    int getmethod = sscanf(buffer,"%15s%s%15s",req->method,req->url,req->version);

    if(getmethod != 3){
        return -1;
    }

    if(strcasecmp(req->method,"POST") == 0){

        char *headerend = strstr(buffer,"\r\n\r\n");

        if(headerend == NULL){
            printf("\nNO body\n");
        }else{

            req->body = headerend + 4;
            char *meta_headers = strstr(buffer,"\r\n");

            while(meta_headers < headerend){
                char *meta_line_end = strstr(meta_headers,"\r\n");

                if(strncasecmp(meta_headers,"content-length",14) == 0){
                    req ->body_length = strtoll(meta_headers + 15,NULL,10);
                    req->body[req->body_length] = '\0';
                }
                meta_headers = meta_line_end + 2;
            }
        }


    }
    return 1;
}

// continuously listens and accepts client connections
void starter(Server *current){

    while(1){
    printf("Waiting for clients\n");

    // create separate socket for each client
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
    
    // reading client request
    char buffer[8192];
    ssize_t Dataread = recv(client_socket,buffer, sizeof(buffer) - 1,0);
    
    if(Dataread > 0){
        
        httpreq req;
        req.body = NULL;
        int parsed = parse(buffer,Dataread,&req);
        if(parsed == 1){
            response(&req,&client_socket);
            
        }else if(parsed == -2){
            // its a very edge case idk why am i doing this but yes too long urls can be sent so need to handle that
            snprintf(req.url,sizeof(req.url),"/home/nakitsura/http-server/public/414.html");
            struct stat too_long_details;
            int long_stat_check = stat(req.url,&too_long_details);
            FILE *too_long = fopen(req.url,"rb");
            req.body_length = too_long_details.st_size;
            req.body = malloc(req.body_length + 1);
            req.body[req.body_length] = '\0';
            if(too_long != NULL){
                fread(req.body,sizeof(char),req.body_length,too_long);
            }
            int status = 414;
            char *msg = "URI Too Long";
            char *content = "text/html";
            okurimasu(&status,&msg,&content,&req,&client_socket);

        }
        
    }else{
        printf("No data read");
    }
    close(client_socket);
    }

}

