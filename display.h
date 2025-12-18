#ifndef __DISPLAY__
#define __DISPLAY__

#include <unistd.h>
#include <stdio.h>
#include <linux/limits.h>
#include <string.h>
#include <pwd.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

extern char homedir[PATH_MAX];
extern char hostname[256];
extern char userid[256];
extern char hostinfo[PATH_MAX];
extern char temp[PATH_MAX];
extern char prev_dir[PATH_MAX];


int get_home_dir(char* home_dir, size_t t1);

int check_subdir(char* home_dir, char* cwd, int l);

void get_relative_dir(char* rel_dir, char* cwd, int l);

void get_display(char* display);


#endif