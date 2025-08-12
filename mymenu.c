#include <ncurses.h>
#include "mymenu.h"
#include <stdlib.h>
#include <string.h>
#include "utils.h"

const char *CHOICES[] = { 
	"START",
	"CONTINUE",
	"DEV MODE",
	"EXIT",
	};

void display_title(){
	
	FILE *fptr  = fopen("assets/spr_title.txt","r");

	char buffer [1000];
	if(fptr  == NULL)
	{
		perror("Cannot open input file");
		endwin();
		exit(EXIT_FAILURE);
	}
	char ch;
	int count =0;
	while (fread(&ch, sizeof(char), 1, fptr))
	{
		buffer[count] = ch;
		count++;
	}
	buffer[count] = '\0';

	pos f_size = {.x = 0, .y =0};
	get_length(buffer, &f_size);
	const int OFFSET_Y = 6;
	int start_y = LINES / 2 - f_size.y - OFFSET_Y;
	if(start_y <0){
		start_y = 0;
	}
	int start_x = (COLS -  f_size.x) / 2;

	char *line = strtok(buffer, "\n");
	int line_offset = 0;
	attron(A_BOLD);

	while (line != NULL) {
		mvprintw(start_y + line_offset, start_x, "%s", line);
		line = strtok(NULL, "\n");
		line_offset++;
	}
	attroff(A_BOLD);
	refresh();

	fclose(fptr);
}

void get_length(char * buffer, pos * f_size){
	int x = 0, y = 1, max_x = 0;
	for(int i=0; buffer[i] != '\0'; i++){
		char ptr = buffer[i];
		if (ptr=='\n'){
			if(x> max_x) max_x = x;
			y++;
			x = 0;
		}else{
			x++;
		}
	}
	if(x> max_x) max_x = x;
	f_size->x = max_x;
	f_size->y = y;
};

int render_menu(){
	WINDOW *menu_win;

	int row,col;
	getmaxyx(stdscr,row,col);
	const int HEIGHT = 10;
	const int WIDTH = 20;
	const int OFFSET_Y= 2;

	int start_x = (col-WIDTH)/2;
	int start_y = (row/2);
	
	menu_win = newwin(HEIGHT, WIDTH, start_y, start_x);
	keypad(menu_win, TRUE);
	
	int highlight= 1;

	print_menu(menu_win, highlight);

	int c=0, choice =-1;
	while(1)
	{	c = wgetch(menu_win);
		switch(c)
		{	case KEY_UP:
				if(highlight == 1)
					highlight = N_CHOICES;
				else
					--highlight;
				break;
			case KEY_DOWN:
				if(highlight == N_CHOICES)
					highlight = 1;
				else 
					++highlight;
				break;
			case '\n':
				choice = highlight;
				break;
			default:
				break;
		}
		print_menu(menu_win, highlight);
		if(choice != -1)
			break;
	}
	
	return choice - 1;
	
};

void print_menu(WINDOW *menu_win, int highlight)
{
	int x, y, i;	

	x = 5;
	y = 2;
	box(menu_win, 0, 0);
	for(i = 0; i < N_CHOICES; ++i)
	{	if(highlight == i + 1)
		{	wattron(menu_win, A_REVERSE); 
			mvwprintw(menu_win, y, x, "%s", CHOICES[i]);
			wattroff(menu_win, A_REVERSE);
		}
		else
			mvwprintw(menu_win, y, x, "%s", CHOICES[i]);
		++y;
	}
	wrefresh(menu_win);
};

void create_menu(){
    display_title();

	int choice;
	// TODO: Complete the Alternative Options
	switch(choice = render_menu()){
		case START:
			break;
		case CONTINUE:
			break;
		case DEV_MODE:
			break;
		case EXIT:
			safe_close("You have selected exit");
			break;
		default:
			break;
	}
	mvprintw(0,0,"Current Choice:%s", CHOICES[choice]);
}