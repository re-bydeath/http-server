#include "parser.h"


int parse(char *buffer, size_t length, httpreq *req){
    buffer[length] = '\0';
    int getmethod =sscanf(buffer,"%s%s%s",req->method,req->url,req->version);

    if(getmethod != 3){
        return -1;
    }

    if(strcmp(req->method,"POST") == 0){
        char *headerend = strstr(buffer,"\r\n\r\n");
        if(headerend == NULL){
            printf("\nNO body\n");
        }else{
          req->body = headerend + 4;
          char *meta_headers = strstr(buffer,"\r\n");
          while(meta_headers < headerend){
            char *meta_line_end = strstr(meta_headers,"\r\n");
            if(strncasecmp(meta_headers,"content-length",14) == 0){
                req-> content = strtoll(meta_headers + 15,NULL,10);
                req->body[req->content] = '\0';
            }
            meta_headers = meta_line_end + 2;
          }
        }
    }
    return 1;
}