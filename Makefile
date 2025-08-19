CC=gcc
CFLAGS=-Wall -Wextra -std=c99
TARGET=shell.exe
TERMINAL=terminal.exe
SOURCE=shell.c
TERMINAL_SOURCE=terminal.c

all: $(TERMINAL) $(TARGET)

$(TERMINAL): $(TERMINAL_SOURCE)
	$(CC) $(CFLAGS) -o $(TERMINAL) $(TERMINAL_SOURCE)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

run: $(TERMINAL)
	$(TERMINAL)

clean:
	del /f $(TARGET) $(TERMINAL)

.PHONY: clean all run