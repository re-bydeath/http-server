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
URLs getchecker(httpreq *req,int *status_code, char **message){
    char tempurl[PATH_MAX];
    char checked[PATH_MAX];
    char *default_path = "/home/nakitsura/http-server/src";
    snprintf(tempurl,sizeof(tempurl),"%s",req->url);

    // check for too long url (greater than PATH_MAX(4096))
    if(strlen(default_path) + strlen(tempurl) >= sizeof(req->url)){
        *status_code = 414;
        *message = "URI Too Long";
        snprintf(req->url,sizeof(req->url),"%s/414.html",default_path);
        return URL_TOO_LONG;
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
            return URL_FOUND;
        }else{
            *status_code = 403;
            *message = "FORBIDDEN";
            snprintf(req->url,sizeof(req->url),"%s/403.html",default_path);
            return URL_FORBIDDEN;
        }
    }else{
        *status_code = 404;
        *message = "NOT FOUND";
        snprintf(req->url,sizeof(req->url),"%s/404.html",default_path);
        return URL_NOT_FOUND;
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
    if(strcmp("GET",req->method)){
    send(*client_socket,req->body,req->body_length,0);
    }

    
}
char* getfiletype(httpreq *req){
    char *dot_separator = strrchr(req->url,'.');
    
    if(dot_separator == NULL || dot_separator == req->url){
        return "application/octet-stream";
    }

    if(strcasecmp(".html",dot_separator) == 0){
        return "text/html";
    }
    if(strcasecmp(".css",dot_separator) == 0){
        return "text/css";
    }
    if(strcasecmp(".md",dot_separator) == 0){
        return "text/plain";
    }
    if(strcasecmp(".js",dot_separator) == 0){
        return "text/javascript";
    }
    if(strcasecmp(".png",dot_separator) == 0){
        return "image/png";
    }
    if(strcasecmp(".jpeg",dot_separator) == 0){
        return "image/jpeg";
    }
    if(strcasecmp(".gif",dot_separator) == 0){
        return "image/gif";
    }

    return "bullshit";
}
void response(httpreq *req, int *client_socket){

    int status_code; 
    char *message = NULL;
    char *default_path = "/home/nakitsura/http-server/src";
    char *content_type = NULL;

    // FOR GET
    if((strcmp(req->method,"GET") == 0) || (strcmp(req->method,"HEAD") == 0)){
        URLs current = getchecker(req,&status_code,&message);
        char filepath[PATH_MAX];
        if(current == URL_FOUND){
            snprintf(filepath,sizeof(filepath),"%s",req->url);
        }else if(current == URL_NOT_FOUND){
            snprintf(filepath,sizeof(filepath),"%s/404.html",default_path);
        }else if(current == URL_FORBIDDEN){
            snprintf(filepath,sizeof(filepath),"%s/403.html",default_path);
        }else if(current == URL_TOO_LONG){
            snprintf(filepath,sizeof(filepath),"%s/414.html",default_path);
        }
        content_type = getfiletype(req);
        struct stat filedetails;
        int stat_check = stat(filepath,&filedetails);

        if(stat_check == 0 && (strcmp(req->method,"GET") == 0) ){
            req->body_length = filedetails.st_size;
            req->body = malloc(req->body_length + 1);
            req->body[req->body_length] = '\0';
            FILE * Required_File = fopen(filepath,"rb");

            if(Required_File != NULL){
                fread(req->body,sizeof(char),req->body_length,Required_File);
                fclose(Required_File);
                okurimasu(&status_code,&message,&content_type,req,client_socket);
            }else{
                perror("could not open the file");

            }
            
        }else if((stat_check == 0) && (strcmp(req->method,"HEAD") == 0)){
            req->body_length = filedetails.st_size;
            okurimasu(&status_code,&message,&content_type,req,client_socket);
        }
    }

}
