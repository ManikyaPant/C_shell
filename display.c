#include "display.h"

#define MAX_L (int)(1e5)

char homedir[PATH_MAX]="";
char hostname[256];
char userid[256];
char hostinfo[PATH_MAX];
char temp[PATH_MAX];

int get_home_dir(char *home_dir, size_t t1)
{
    if(strcmp(homedir,"")!=0){
        strcpy(home_dir,homedir);
        return 1;
    }
    struct passwd *pw = getpwuid(getuid());
    if (getcwd(home_dir, t1) == NULL)
    {
        return 0;
    }
    else
        return 1;
}

int check_subdir(char *home_dir, char *cwd, int l)
{
    //    check if the first l characters of both are same
    const int result = strncmp(home_dir, cwd, l);
    if(result!=0) {
        // printf("comparsion failed\n");
        // printf("home_dir: %s\n", home_dir);
        // printf("cwd: %s\n", cwd);
        // printf("length compared: %d\n", l);
        // printf("strncmp result: %d\n", result);
    }
    return (result == 0);
}
void get_relative_dir(char *rel_dir, char *cwd, int l)
{
    const int n = strlen(cwd);
    int idx = 0;
    for (int i = l; i < n; i++)
    {
        rel_dir[idx++] = cwd[i];
    }
    rel_dir[idx] = '\0';
}

void get_display(char *display)
{
    char cwd[PATH_MAX];
    char rel_dir[PATH_MAX];

    if (get_home_dir(homedir, sizeof(homedir)))
    {
    //    printf("Home dir: %s\n", homedir); 
        getcwd(cwd, sizeof(cwd));
        if (check_subdir(homedir, cwd, strlen(homedir)))
        {
            // now remove the same part
            // printf("this CWD is inside home: %s\n", cwd);
            get_relative_dir(rel_dir, cwd, strlen(homedir));
            
            char temp[256] = "~";
            strcat(temp, rel_dir);
            strcpy(rel_dir, temp);

            
        }
        else
        {
            // relative directory would be the same as cwd;
             strcpy(rel_dir, cwd);

        }

        // now get the display pattern
        // snprintf(display , MAX_L, "%s@%s:%s$ ", userid, hostname, rel_dir);
        snprintf(display, MAX_L,ANSI_COLOR_RED "%s@" ANSI_COLOR_YELLOW "%s:%s$" ANSI_COLOR_RESET, userid, hostname, rel_dir);
    }

    else
    {
        printf("ERROR getting home_dir");
    }
}

