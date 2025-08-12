#include <ncurses.h>
#include "mymenu.h"
#include <stdlib.h>
#include <string.h>
#include "utils.h"

void game();

int main(){
	initscr();
	keypad(stdscr, TRUE);
	noecho();
	raw();

	game();
	
	safe_close(NULL);
	
	return 0;
}

void game(){
	create_menu();
};
