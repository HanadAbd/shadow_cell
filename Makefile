all: clean compile run

clean: 
	rm -f ncurses
compile: clean
	gcc ncurses.c -o ncurses -lncurses -lmenu utils.c mymenu.c
run: compile
	./ncurses