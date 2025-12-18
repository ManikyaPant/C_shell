#ifndef __PROCESS_H__
#define __PROCESS_H__  

extern int foreground_process_pid;
#define MAX_BG_PROCS 100
extern int bg_procs[MAX_BG_PROCS];
extern int bg_procs_count;
void execute_foreground(char* command);
void execute_background(char* command);

#endif