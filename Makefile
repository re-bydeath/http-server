Flags := -Wall -Wextra 
server : main.c server.c server.h
	gcc $(Flags) main.c server.c parser.c -o server

clean :
	rm -r server

.PHONY : clean