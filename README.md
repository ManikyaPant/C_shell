# Custom C Shell

This project is a custom shell implementation written in C. It mimics some of the core functionalities of a standard Unix shell, including command execution, built-in commands, signal handling, and I/O redirection.

## Features

- **Custom Prompt:** Displays the username, hostname, and the current working directory, with `~` representing the home directory.
- **Command Execution:** Supports both foreground and background (`&`) processes.
- **Built-in Commands:**
    - `cd`: Change directory. Supports `~` (home), `-` (previous directory), `.` (current), and `..` (parent).
    - `pwd`: Print the current working directory.
    - `echo`: Print arguments to the console, collapsing multiple spaces/tabs into a single space.
    - `history`: Displays the last 10 commands entered.
- **Command History:** Persistently stores command history in a file (`history.txt`) and loads it on startup.
- **I/O Redirection:** Supports input (`<`) and output (`>`) redirection.
- **Quoted Arguments:** Correctly handles arguments enclosed in double quotes for commands like `grep`.
- **Signal Handling:**
    - `Ctrl+C` (SIGINT): Terminates the currently running foreground process but does not exit the shell. Background processes are unaffected.
    - `Ctrl+D` (EOF): Exits the shell gracefully.
- **Zombie Process Handling:** Automatically reaps terminated background child processes to prevent them from becoming zombies.

## Getting Started

### Prerequisites

- A C compiler (like `gcc`)
- `make`

### Compilation

To compile the shell, simply run the `make` command in the project's root directory:

```bash
make
```

This will create an executable file named `app`.

### Running the Shell

To start the shell, run the compiled executable:

```bash
./app
```

## Usage Examples

### Basic Commands

```bash
# Run a command in the foreground
ls -l

# Run a command in the background
sleep 10 &
```

### Changing Directories

```bash
# Go to the home directory
cd ~

# Go to a specific path
cd /var/log

# Go to the previous directory
cd -
```

### I/O Redirection

```bash
# Write the output of ls to a file
ls -a > output.txt

# Use the contents of a file as input for sort
sort < file.txt
```

### Using `grep` with Quoted Arguments

```bash
grep "search phrase" document.txt
```
