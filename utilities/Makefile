# Builds all four utilities with the flags required by the assignment.
CC = gcc
CFLAGS = -Wall -Werror

PROGRAMS = my-cat my-grep my-zip my-unzip

all: $(PROGRAMS)

%: %.c
	$(CC) -o $@ $< $(CFLAGS)

clean:
	rm -f $(PROGRAMS)

.PHONY: all clean
