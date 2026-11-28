CFLAGS = -std=c99 -Wall -Wextra -pedantic -D_XOPEN_SOURCE=700

tree: main.c
	$(CC) $(CFLAGS) -o $@ main.c

clean:
	rm -f tree

.PHONY: clean
