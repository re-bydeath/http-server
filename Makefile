Flags := -Wall -Wextra -Iheaders
server : main.c server.c response.c headers/server.h headers/response.h 
	gcc $(Flags) main.c server.c response.c -o server

clean :
	rm -r server

.PHONY : clean