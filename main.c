#include "server.h"

int main(){
    Server current = Initialise(AF_INET,SOCK_STREAM,0,8080,5,INADDR_ANY,starter);
    current.starter(&current);    
    return 0;
}