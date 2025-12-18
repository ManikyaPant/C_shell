#ifndef __HISTORY_H__
#define __HISTORY_H__
extern char** history_array;
void put_history_to_array(const char* command);
void put_history_to_file(const char *home_dir);
void read_history(const char *home_dir);
void print_history();
#endif