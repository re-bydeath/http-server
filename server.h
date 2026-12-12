#ifndef server_h
#define server_h
#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
#include<arpa/inet.h>
#include<string.h>

typedef struct Server Server;
struct Server{
    int type;
    int tcp;
    int protocol;
    int port;
    int connection_limit;
    u_long ip;

    int server_socket;
    struct sockaddr_in server_address;

    void (*starter)(Server *current);
  
};

Server Initialise(int type,int tcp,int protocol,int port,int connection_limit,u_long ip, void(*starter)(Server *current));
void starter(Server *current);
#endif