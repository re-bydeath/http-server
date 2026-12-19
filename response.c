#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<sys/stat.h>
#include<limits.h>
#include "server.h"
#include "response.h"

/*  Maps the url to default directory of server 
    which is = /home/nakitsura/http-server/http-server/src
    finds for attacks which use .. for directory jumping

*/ 
int URL_checker(httpreq *req,int *status_code, char **message){
    char tempurl[PATH_MAX];
    char checked[PATH_MAX];
    char *default_path = "/home/nakitsura/http-server/src";
    snprintf(tempurl,sizeof(tempurl),"%s",req->url);

    // check for too long url (greater than PATH_MAX(4096))
    if(strlen(default_path) + strlen(tempurl) >= sizeof(req->url)){
        *status_code = 414;
        *message = "URI Too Long";
        return 2;
    }
    // map the requested url to our default path
    if(strcmp("/",req->url) == 0){
        snprintf(req->url,sizeof(req->url),"%s/index.html",default_path);
    }else{
        snprintf(req->url,sizeof(req->url),"%s%s",default_path,tempurl);
    }

    char *integrity = realpath(req->url,checked);

    if(integrity != NULL){
        if(strncmp(default_path,checked,strlen(default_path)) == 0){
            *status_code = 200;
            *message = "OK";
            return 1;
        }else{
            *status_code = 403;
            *message = "FORBIDDEN";
            return -1;
        }
    }else{
        *status_code = 404;
        *message = "NOT FOUND";
        return 0;
    }

}

void okurimasu(int *status_code,char **message,char **content_type,httpreq *req,int *client_socket){
    char headers[512];
    int header_length = snprintf(headers,sizeof(headers),
                        "HTTP/1.1 %d %s\r\n"
                        "Content-Type: %s\r\n"
                        "Content-Length: %zd\r\n"
                        "Connection: close\r\n"
                        "\r\n",
                        *status_code,*message,*content_type,req->body_length);
    
    send(*client_socket,headers,header_length,0);
    send(*client_socket,req->body,req->body_length,0);

    
}
void getfiletype(){


}
void response(httpreq *req, int *client_socket){

    int status_code; 
    char *message = NULL;
    char *content_type = NULL;

    // FOR GET
    if(strcasecmp(req->method,"GET") == 0){
        struct stat filedetails;
        int file_exists = URL_checker(req,&status_code,&message);
        
        if(file_exists == 0){
            stat("/home/nakitsura/http-server/src/404.html",&filedetails);
            content_type = "text/html";
            req->body_length = filedetails.st_size;
            req->body = malloc(filedetails.st_size);
            FILE* Not_found_desu = fopen("/home/nakitsura/http-server/src/404.html","rb");
            
            if(req->body != NULL){
                fread(req->body,sizeof(char),filedetails.st_size,Not_found_desu);
            }
            fclose(Not_found_desu);

        }else if(file_exists == -1){
            stat("/home/nakitsura/http-server/src/403.html",&filedetails);
            content_type = "text/html";
            req->body_length = filedetails.st_size;
            req->body =  malloc(filedetails.st_size);
            FILE* Forbidden_desu = fopen("/home/nakitsura/http-server/src/403.html","rb");

            if(req->body != NULL){
                fread(req->body,sizeof(char),filedetails.st_size,Forbidden_desu);
            }
            fclose(Forbidden_desu);

        }else if(file_exists == 2){
            stat("/home/nakitsura/http-server/src/414.html",&filedetails);
            content_type = "text/html";
            req->body_length = filedetails.st_size;
            req->body = malloc(filedetails.st_size);
            FILE* Ooki_desu = fopen("/home/nakitsura/http-server/src/414.html","rb");

            if(req->body != NULL){
                fread(req->body,sizeof(char),filedetails.st_size,Ooki_desu);
            }
            fclose(Ooki_desu);

        }else if(file_exists == 1){
            stat(req->url,&filedetails);
            req->body_length = filedetails.st_size;
            req->body = malloc(filedetails.st_size);
            FILE* Aru_desu = fopen(req->url,"rb");
            content_type = "text/html";

            if(req->body != NULL){
                fread(req->body,sizeof(char),filedetails.st_size,Aru_desu);
            }
            fclose(Aru_desu);
        }
        okurimasu(&status_code,&message,&content_type,req,client_socket);
        free(req->body);
    }

}
