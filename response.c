#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<sys/stat.h>
#include<limits.h>
#include<fcntl.h>
#include<unistd.h>
#include<libgen.h>
#include "server.h"
#include "response.h"

/*  Maps the url to default directory of server 
    which is = /home/nakitsura/http-server/http-server/public
    finds for attacks which use .. for directory jumping

*/ 
void getchecker(httpreq *req,int *status_code, char **message,int *stat_check,struct stat *filedetails){
    char tempurl[PATH_MAX];
    char checked[PATH_MAX];
    char *default_path = "/home/nakitsura/http-server/public";
    snprintf(tempurl,sizeof(tempurl),"%s",req->url);

    // check for too long url (greater than PATH_MAX(4096))
    if(strlen(default_path) + strlen(tempurl) >= sizeof(req->url)){
        *status_code = 414;
        *message = "URI Too Long";
        snprintf(req->url,sizeof(req->url),"%s/414.html",default_path);
        
    }
    // map the requested url to our default path
    if(strcmp("/",req->url) == 0){
        snprintf(req->url,sizeof(req->url),"%s/index.html",default_path);
    }else{
        snprintf(req->url,sizeof(req->url),"%s%s",default_path,tempurl);
    }

    char *integrity = realpath(req->url,checked);
    
    if(integrity != NULL){
        *stat_check = stat(checked,filedetails);
        size_t root_len = strlen(default_path);
        int within_root = (strncmp(default_path,checked,root_len) == 0) && (checked[root_len] == '/');
        if(*stat_check == 0 && within_root && S_ISREG(filedetails->st_mode)){
            *status_code = 200;
            *message = "OK";
            snprintf(req->url,sizeof(req->url),"%s",checked);
            
        }else{
            *status_code = 403;
            *message = "FORBIDDEN";
            snprintf(req->url,sizeof(req->url),"%s/403.html",default_path);
            
        }
    }else{
        *status_code = 404;
        *message = "NOT FOUND";
        snprintf(req->url,sizeof(req->url),"%s/404.html",default_path);
        
    }

}


int Postchecker(httpreq *req,char *default_path){
    char tempcopy[PATH_MAX];
    char Checked[PATH_MAX];

    // make tempcopy of req->url and attach it to the default path
    snprintf(tempcopy,sizeof(tempcopy),"%s",req->url);
    snprintf(req->url,sizeof(req->url),"%s%s",default_path,tempcopy);
    
    // check the filename itself if it is .. or .
    /*
        return conventions i aint declaring a enum for this shit
        0 = valid
        -1 = forbidden 
        -2 = not found
    */
    char *filename = basename(req->url);
    if(strcmp(filename,".") == 0 || strcmp(filename,"..") == 0){
        snprintf(req->url,sizeof(req->url),"%s/403.html",default_path);
        printf("you file name error\n");
        return -1;
    }
   
    // ditch the filename and check if directory exists or it is forbidden
    char *Parent_directory = dirname(req->url);
    char *real_check = realpath(Parent_directory,Checked);
    printf("checked : %s\n",Checked);
    // if realpath return null file doesnt exist
    if(real_check != NULL){
        // compare if checked path is starting same as default
        if(strncmp(Checked,default_path,strlen(default_path)) == 0){
            snprintf(req->url,sizeof(req->url),"%s/%s",Checked,filename);
            return 0;
        }else{
            snprintf(req->url,sizeof(req->url),"%s/403.html",default_path);
            printf("inside the realcheck \n");
            return -1;
        }
        
    }else{
        snprintf(req->url,sizeof(req->url),"%s/404.html",default_path);
        return -2;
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
    if(strcmp(req->method,"HEAD") == 0){
        send(*client_socket,headers,header_length,0);
    }
    else{
        send(*client_socket,headers,header_length,0);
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
    char *default_path = "/home/nakitsura/http-server/public";
    char *content_type = NULL;
    int stat_check = 0;
    struct stat filedetails;
   
    
    
    // FOR GET
    if((strcmp(req->method,"GET") == 0) || (strcmp(req->method,"HEAD") == 0)){
        getchecker(req,&status_code,&message,&stat_check,&filedetails);
        stat_check = stat(req->url,&filedetails);
        content_type = getfiletype(req);
        if(stat_check == 0  && (strcmp(req->method,"GET") == 0) ){
            req->body_length = filedetails.st_size;
            req->body = malloc(req->body_length + 1);
            req->body[req->body_length] = '\0';
            FILE * Required_File = fopen(req->url,"rb");

            if(Required_File != NULL){
                fread(req->body,sizeof(char),req->body_length,Required_File);
                fclose(Required_File);
                okurimasu(&status_code,&message,&content_type,req,client_socket);
                free(req->body);
                req->body = NULL;
            }else{
                perror("could not open the file");

            }
            
        }else if(stat_check == 0 && (strcmp(req->method,"HEAD") == 0)){
            req->body_length = filedetails.st_size;
            okurimasu(&status_code,&message,&content_type,req,client_socket);
        }
    }
    // for POST and PUT Methods
    else if((strcmp(req->method,"POST") == 0) ||(strcmp(req->method,"PUT"))){

        int Post_action = Postchecker(req,default_path);
        char writing_path[PATH_MAX];
        snprintf(writing_path,sizeof(writing_path),"%s",req->url);
        int open_fd;

        // check which action to perform and set the status code and message
        if(Post_action == 0){
            
            char filepath[PATH_MAX];
            if(realpath(req->url,filepath) == NULL){
                open_fd = open(writing_path,O_WRONLY | O_CREAT | O_EXCL,0644);
                if(open_fd < 0){
                    status_code = 500;
                    message = "Internal Server Error";
                    snprintf(req->url,sizeof(req->url),"%s/500.html",default_path);
                    
                }
                else{
                    
                    write(open_fd,req->body,req->body_length);
                    write(open_fd,"\n",1);
                    close(open_fd);
                    status_code = 201;
                    message = "created";
                    snprintf(req->url,sizeof(req->url),"%s/201.html",default_path);
                }
               
            }else{
                open_fd = open(writing_path,O_WRONLY | O_APPEND, 0644);
                if(open_fd < 0){
                    status_code = 500;
                    message = "Internal Server Error";
                    snprintf(req->url,sizeof(req->url),"%s/500.html",default_path);
                }
                else{
                    write(open_fd,req->body,req->body_length);
                    write(open_fd,"\n",1);
                    status_code = 200;
                    message = "OK";
                    snprintf(req->url,sizeof(req->url),"%s/200.html",default_path);
                }
            }
        }else if(Post_action == -1){
            status_code = 403;
            message = "Forbidden";
        }else if(Post_action == -2){
            status_code = 404;
            message = "Not";
        }
        content_type = getfiletype(req);
        req->body = NULL;
        stat_check = stat(req->url,&filedetails);
        req->body_length = filedetails.st_size;
        req->body = malloc(req->body_length);
        FILE* Post_response = fopen(req->url,"rb");
        if(Post_response != NULL){
            fread(req->body,sizeof(char),req->body_length,Post_response);

        }

        okurimasu(&status_code,&message,&content_type,req,client_socket);
        
    }

}
