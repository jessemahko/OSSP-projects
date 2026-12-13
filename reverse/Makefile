CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -std=c99 -g

reverse: reverse.c
	$(CC) $(CFLAGS) -o reverse reverse.c

test: reverse
	./test.sh

clean:
	rm -f reverse

.PHONY: test clean
