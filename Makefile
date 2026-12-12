Flags := -Wall -Wextra 
server : main.c server.c server.h
	gcc $(Flags) main.c server.c -o server

clean :
	rm -r server

.PHONY : clean