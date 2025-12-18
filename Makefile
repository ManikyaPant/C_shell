CC = gcc
# CFLAGS = -Wall -Wextra -g

extra:= $(wildcard *.h.gch)
# All source files
SRCS = display.c commands.c history.c process.c main.c 

# Automatically turn .c → .o
OBJS = $(SRCS:.c=.o)

# Name of the final executable
TARGET = app

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

# Implicit rule builds each .o from .c:
#   gcc -c CFLAGS file.c -o file.o
# So we do NOT need to write rules for a.o, b.o, main.o.

clean:
	rm -f $(OBJS) $(TARGET)	 $(extra) 
