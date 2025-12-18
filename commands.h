#ifndef __COMMANDS__
#define __COMMANDS__

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>



char* ltrim(char*s);   // function to remove spaces from on end 
char* rtrim(char* s); //function to remove space from the other end
char* trim_begin_end(char *s); //removes spaces from both the ends
int process_command(char* s, char** buff);
int check_foreground_background(char* s);



#endif





