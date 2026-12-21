#ifndef RESPONSE_H
#define RESPONSE_H



void response(httpreq *req,int *client_socket);
void okurimasu(int *status_code,char **message,char **content_type,httpreq *req,int *client_socket);
#endif