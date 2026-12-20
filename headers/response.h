#ifndef RESPONSE_H
#define RESPONSE_H

typedef enum{
    URL_FOUND,URL_NOT_FOUND,URL_FORBIDDEN,URL_TOO_LONG
}URLs;

void response(httpreq *req,int *client_socket);
#endif