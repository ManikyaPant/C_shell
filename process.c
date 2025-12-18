#include "process.h"
#include "history.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64
int bg_procs[MAX_BG_PROCS];
int bg_procs_count = 0;

void handle_redirection(char **args) {
    for (int j = 0; args[j] != NULL; j++) {
        if (strcmp(args[j], ">") == 0) {
            args[j] = NULL; 
            if (args[j+1] == NULL) {
                fprintf(stderr, "Error: No output file specified\n");
                exit(EXIT_FAILURE);
            }
            int fd = open(args[j+1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd == -1) {
                perror("Failed to open output file");
                exit(EXIT_FAILURE);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        } else if (strcmp(args[j], "<") == 0) {
            args[j] = NULL;
            if (args[j+1] == NULL) {
                fprintf(stderr, "Error: No input file specified\n");
                exit(EXIT_FAILURE);
            }
            int fd = open(args[j+1], O_RDONLY);
            if (fd == -1) {
                perror("Failed to open input file");
                exit(EXIT_FAILURE);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
    }
}

void execute_foreground(char *command) {
    char *args[MAX_ARGS];
    int i = 0;

    command[strcspn(command, "\n")] = 0;
    put_history_to_array(command);
    
    char *p = command;
    while (*p && i < MAX_ARGS - 1) {
        while (*p == ' ' || *p == '\t') p++; // Skip leading whitespace
        if (*p == '\0') break;

        if (*p == '"') {
            p++; // Skip opening quote
            char *start = p;
            while (*p && *p != '"') p++;
            if (*p == '"') {
                *p = '\0'; // Terminate the string at the closing quote
                p++;
            }
            args[i++] = start;
        } else {
            char *start = p;
            while (*p && *p != ' ' && *p != '\t') p++;
            if (*p) {
                *p = '\0';
                p++;
            }
            args[i++] = start;
        }
    }
    args[i] = NULL;

    if (args[0] == NULL) return;

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
    } 
    else if (pid == 0) {
        // --- CHILD PROCESS ---
        handle_redirection(args);

        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
        }
        exit(EXIT_FAILURE);
    } 
    else {
        extern int foreground_process_pid;
        foreground_process_pid = pid;
        
        int status;
        while (waitpid(pid, &status, 0) == -1 && errno == EINTR);
        
        foreground_process_pid = 0;  
    }
}

void execute_background(char *command) {
    char *args[MAX_ARGS];
    int i = 0;

    command[strcspn(command, "\n")] = 0;
    
    put_history_to_array(command); 

    char *p = command;
    while (*p && i < MAX_ARGS - 1) {
        while (*p == ' ' || *p == '\t') p++; // Skip leading whitespace
        if (*p == '\0') break;

        if (*p == '"') {
            p++; // Skip opening quote
            char *start = p;
            while (*p && *p != '"') p++;
            if (*p == '"') {
                *p = '\0'; // Terminate the string at the closing quote
                p++;
            }
            args[i++] = start;
        } else {
            char *start = p;
            while (*p && *p != ' ' && *p != '\t') p++;
            if (*p) {
                *p = '\0';
                p++;
            }
            args[i++] = start;
        }
    }
    args[i] = NULL;

    if (args[0] == NULL) return;

    // Remove '&' if it is the last argument
    if (i > 0 && strcmp(args[i - 1], "&") == 0) {
        args[i - 1] = NULL;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
    } 
    else if (pid == 0) {
        setpgid(0, 0); // Put the background process in its own process group
        handle_redirection(args);

        if (execvp(args[0], args) == -1) {
            perror("Command execution failed");
        }
        exit(EXIT_FAILURE);
    } 
    else {
        if (bg_procs_count < MAX_BG_PROCS) {
            bg_procs[bg_procs_count++] = pid;
        } else {
            fprintf(stderr, "Too many background processes.\n");
        }
        printf("[Background PID]: %d\n", pid);
    }
}