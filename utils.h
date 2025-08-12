#ifndef UTILS_H
#define UTILS_H

typedef struct{
	int x;
	int y;
} pos;

typedef enum {
    START = 0,
    CONTINUE,
	DEV_MODE,
    EXIT,
    N_CHOICES  
} MenuOption;

void safe_close(char *message);
void err_close(char * message);

#endif