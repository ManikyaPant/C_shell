#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY 20
#define HISTORY_FILE "history.txt"

// Global storage for the history
char *history_array[MAX_HISTORY]; 
int history_count = 0;

// 1. Add command to memory (Handle shifting & deduplication)
void put_history_to_array(const char* command) {
    // REQUIREMENT: Deduplication (check if same as previous)
    if (history_count > 0) {
        if (strcmp(history_array[history_count - 1], command) == 0) {
            return; // Duplicate found, do not add
        }
    }

    // Case A: Array is not full yet
    if (history_count < MAX_HISTORY) {
        history_array[history_count] = strdup(command); // Allocate and copy
        history_count++;
    } 
    // Case B: Array is full (Overwrite oldest)
    else {
        free(history_array[0]); // Free the string at index 0
        
        // Shift everything to the left
        for (int i = 0; i < MAX_HISTORY - 1; i++) {
            history_array[i] = history_array[i+1];
        }
        
        // Add new command at the very end
        history_array[MAX_HISTORY - 1] = strdup(command);
    }
}

// 2. Save to file (Using home_dir argument)
void put_history_to_file(const char *home_dir) {
    if (home_dir == NULL) return;

    char path[1024];
    snprintf(path, sizeof(path), "%s/%s", home_dir, HISTORY_FILE);

    FILE *history_file = fopen(path, "w");
    if (history_file == NULL) {
        perror("Error opening history file for writing");
        return;
    }

    for (int i = 0; i < history_count; i++) {
        if (history_array[i] != NULL) {
            fprintf(history_file, "%s\n", history_array[i]);
        }
    }
    fclose(history_file);
}

// 3. Read from file (Using home_dir argument)
void read_history(const char *home_dir) {
    if (home_dir == NULL) return;

    char path[1024];
    snprintf(path, sizeof(path), "%s/%s", home_dir, HISTORY_FILE);

    FILE *history_file = fopen(path, "r");
    if (history_file == NULL) {
        // File usually doesn't exist on first run. Not an error.
        return; 
    }

    char line[1024];
    history_count = 0; // Reset count

    // Initialize array
    for(int i=0; i<MAX_HISTORY; i++) history_array[i] = NULL;

    while (fgets(line, sizeof(line), history_file)) {
        if (history_count >= MAX_HISTORY) break;

        line[strcspn(line, "\n")] = 0; // Strip newline
        history_array[history_count] = strdup(line);
        history_count++;
    }
    fclose(history_file);
}

// 4. Display logic (Last 10 commands)
void print_history() {
    int start_index = 0;
    
    // If we have > 10 commands, start from (total - 10)
    if (history_count > 10) {
        start_index = history_count - 10;
    }

    for (int i = start_index; i < history_count; i++) {
        printf("%d %s\n", i + 1, history_array[i]);
    }
}