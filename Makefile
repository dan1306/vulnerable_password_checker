# Makefile for vulnerable password checker
# WARNING: This is deliberately vulnerable code for educational purposes only!

CC = gcc
CFLAGS = -Wall -Wextra -g -fno-stack-protector -z execstack -D_FORTIFY_SOURCE=0
TARGET = vulnerable_password_checker
SOURCE = main.c

# Disable security features to make vulnerabilities more apparent
CFLAGS += -fno-stack-protector -z execstack -D_FORTIFY_SOURCE=0

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET) password_log.txt

run: $(TARGET)
	./$(TARGET)

# Debug version with additional flags to make vulnerabilities more visible
debug: CFLAGS += -g3 -O0 -fno-omit-frame-pointer
debug: $(TARGET)

.PHONY: all clean run debug

