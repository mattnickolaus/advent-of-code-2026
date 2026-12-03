# Default Compiler and Flags (Linux)
CC = gcc
CFLAGS = -Wall -g

# Windows Cross-Compiler and Flags
# Note: Ensure you have 'mingw-w64' installed on your Linux system
WCC = x86_64-w64-mingw32-gcc

# Source files (.h files are included for tracking)
SRC = day_2_1.c day_2_2.c mutil.h

# --- Targets ---
.PHONY: all linux windows clean

all: linux

# Build for Linux
linux: ../day_2_1 ../day_2_2

../day_2_1: $(SRC)
	$(CC) -o ../day_2_1 day_2_1.c mutil.h $(CFLAGS)
# !FYI - $@ is shorthand for the target and $^ similarly is for the prerequisites (like .c files)

../day_2_2: $(SRC)
	$(CC) -o ../day_2_2 day_2_2.c mutil.h $(CFLAGS)

# Build for Windows
windows: ../day_2_1.exe ../day_2_2.exe

../day_2_1.exe: $(SRC)
	$(WCC) -o ../day_2_1 day_2_1.c mutil.h $(CFLAGS)

../day_2_2.exe: $(SRC)
	$(WCC) -o ../day_2_2 day_2_2.c mutil.h $(CFLAGS)

clean:
	rm -f ../day_2_1 ../day_2_2 ../day_2_1.exe ../day_2_2.exe
