#ifndef SERVER_H
#define SERVER_H

#include<sys/types.h>
#include<netinet/in.h>
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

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

typedef struct httpreq httpreq;

struct httpreq{
    char method[16];
    char url[PATH_MAX];
    char version[16];
    // ssize_t content;
    ssize_t body_length;
    char *body;
};

Server Initialise(int type,int tcp,int protocol,int port,int connection_limit,u_long ip, void(*starter)(Server *current));
void starter(Server *current);
int parse(char *buffer, size_t length, httpreq *req);
#endif