#include "display.h"
#include "commands.h"
#include "history.h"
#include "signal.h"
#include "process.h"
#include "sys/wait.h"

char prev_dir[PATH_MAX] = "";
int foreground_process_pid = 0;
extern int bg_procs[MAX_BG_PROCS];
extern int bg_procs_count;

void handle_sigchld(int sig)
{
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        for (int i = 0; i < bg_procs_count; i++) {
            if (bg_procs[i] == pid) {
                printf("Background process %d finished.\n", pid);
                // Shift remaining elements to the left
                for (int j = i; j < bg_procs_count - 1; j++) {
                    bg_procs[j] = bg_procs[j + 1];
                }
                bg_procs_count--;
                break;
            }
        }
    }
}

void handle_sigint(int sig)
{
    // This handler should be empty for the shell itself.
    // The signal will be sent to the foreground process group.
}

int main()
{
    signal(SIGCHLD, handle_sigchld);
    signal(SIGINT, handle_sigint);
    gethostname(hostname, sizeof(hostname));
    getlogin_r(userid, sizeof(userid));

    char display[PATH_MAX];
    prev_dir[0] = '\0';

    printf("\e[1;1H\e[2J");
    while (1)
    {
        get_display(display);
        printf("%s", display);

        //   wait for prompt()
        char line[256];
        int i;
        read_history(homedir);
        if (fgets(line, sizeof(line), stdin))
        {
            char *buff = NULL;
            // checking if it is end of line(ctrl+d)

            process_command(line, &buff);
            if (buff != NULL)
                printf("%s", buff);
            put_history_to_file(homedir);

            free(buff);
            buff = NULL;
        }
        // this means ctrl+d was pressed
        else
        {
            printf("\n");
            // kill the background processes if any or any foreground
            for (int i = 0; i < bg_procs_count; i++) {
                kill(bg_procs[i], SIGKILL);
            }
            put_history_to_file(homedir);
            {
                return 0;
            }
        }
    }

    return 0;
}