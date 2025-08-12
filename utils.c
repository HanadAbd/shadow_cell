#include <ncurses.h>
#include <stdlib.h>

void err_close(char * message){
	perror(message);
	endwin();
	exit(EXIT_FAILURE);
}
void safe_close(char *message) {
    clear();
	if(message){
		mvprintw(0, 0, "%s\n", message);
	}else{
		mvprintw(0, 0, "You have default exited\n");
	}
    refresh();

    getch();
    endwin();
    exit(EXIT_SUCCESS);
}
