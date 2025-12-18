#include "commands.h"
#include <linux/limits.h>
#include "unistd.h"
#include "display.h"
#include "history.h"
#include "process.h"

#define YES printf("YES\n");

char *ltrim(char *s)
{
    while (isspace(*s))
        s++;
    return s;
}

char *rtrim(char *s)
{

    char *back = s + strlen(s);
    while (isspace(*--back))
        ;
    *(back + 1) = '\0';
    return s;
}

char *trim_begin_end(char *s)
{

    return rtrim(ltrim(s));
}


int check_foreground_background(char* s){
    int len = strlen(s);
    if(len==0) return 0;
    if(s[len-1]=='&'){
        return 1; // background
    }
    return 0; // foreground
}



int process_command(char *s, char **buff)
{
    s = trim_begin_end(s);
    const char d[4] = " ";
    char command[256];
    strcpy(command, s);
    char *tok;
    // logic extract the words separated by space
    tok = strtok(s, d);
    if (tok != NULL)
    {
        put_history_to_array(tok);
        if (strcmp(tok, "echo") == 0)
        {
            *buff = (char *)malloc(512 * sizeof(char));
            (*buff)[0] = '\0'; // Ensure buffer is empty

            char *echo_tok = strtok(NULL, " \t");
            while (echo_tok != NULL)
            {
                strcat(*buff, echo_tok);
                echo_tok = strtok(NULL, " \t");
                if (echo_tok != NULL)
                {
                    strcat(*buff, " ");
                }
            }
            strcat(*buff, "\n");
            return 1;
        }

        // ###################### PWD command handling #####################

        if (strcmp(tok, "pwd") == 0)
        {

            *buff = (char *)(malloc(512 * sizeof(char)));
            char cwd[PATH_MAX];
            if (getcwd(cwd, sizeof(cwd)) != NULL)
            {
                sprintf(*buff, "%s\n", cwd);
            }
            else
            {
                sprintf(*buff, "Error getting current directory\n");
            }
            return 1;
        }

        //     #################       CD command handling      #####################

        if (strcmp(tok, "cd") == 0)
        {
            char cwd_old[PATH_MAX];
            getcwd(cwd_old, sizeof(cwd_old));
            tok = strtok(NULL, d);
            char *tok_2 = NULL;
            tok_2 = strtok(NULL, d);
            if (tok_2 != NULL)
            {
                // more than one argument
                *buff = (char *)(malloc(512 * sizeof(char)));
                sprintf(*buff, "cd: too many arguments for the command\n");
                return 0;
            }
            if (tok == NULL || strcmp(tok, "~") == 0)
            {
                // go to home directory
                if (chdir(homedir) != 0)
                {
                    sprintf(*buff, "Error changing to home directory\n");
                    return 0;
                }
                else
                {
                    strcpy(prev_dir, cwd_old);
                }
                return 1;
            }

            if (strcmp(tok, "-") == 0)
            {
                if (strcmp(prev_dir, "") == 0)
                {
                    *buff = (char *)(malloc(512 * sizeof(char)));
                    sprintf(*buff, "cd: OLDPWD not set\n");
                    return 0;
                }
                // go to previous directory

                if (chdir(prev_dir) != 0)
                {

                    sprintf(*buff, "Error changing to previous directory\n");
                    return 0;
                }
                else
                {
                    *buff = (char *)(malloc(512 * sizeof(char)));
                    strcpy(prev_dir, cwd_old);
                    sprintf(*buff, "Changing to previous directory: %s\n", prev_dir);
                }
                return 1;
            }

            if (strcmp(tok, "..") == 0)
            {
                // go to parent directory

                if (chdir("..") != 0)
                {
                    // strcpy(prev_dir, cwd_old);
                    sprintf(*buff, "Error changing to parent directory\n");
                    exit(1);
                    return 0;
                }
                else
                {
                    // printf("Changed to parent directory\n");

                    strcpy(prev_dir, cwd_old);
                    // sprintf(*buff, "Changed to parent directory\n");
                }
                return 1;
            }
            else
            {
                // extract the path and change to that directory
                *buff = (char *)(malloc(512 * sizeof(char)));
                if (chdir(tok) != 0)
                {

                    sprintf(*buff, "Error changing to directory %s\n", tok);
                    return 0;
                }
                else
                {
                    snprintf(*buff, 512, "%s\n", tok);
                    strcpy(prev_dir, cwd_old);
                }
                return 1;
            }
        }

        // ############### history command handling #####################

        if(strcmp(tok, "history") == 0)
        {
           print_history();
        }
       

        // handling commands that are not of builtin

        else {
           if(check_foreground_background(command)) {
               // background process
               execute_background(command);
           } else {
               // foreground process
              
               execute_foreground(command);
           }
        }
    }
}