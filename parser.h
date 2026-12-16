#ifndef PARSER_H
#define PARSER_H
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct httpreq httpreq;

struct httpreq{
    char method[12];
    char url[128];
    char version[12];
    ssize_t content;
    char *body;
};
int parse(char *buffer, size_t length, httpreq *req);
#endif