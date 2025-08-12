#ifndef MYMENU_H
#define MYMENU_H

#include "utils.h"

void create_menu();
void display_title();
int render_menu();
void print_menu(WINDOW *menu_win, int highlight);
void get_length(char * buffer, pos * f_size);

#endif