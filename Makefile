PREFIX = /usr/local
CFLAGS = -std=c99 -Wall -Wextra -pedantic -D_XOPEN_SOURCE=700

tree: main.c
	$(CC) $(CFLAGS) -o $@ main.c

clean:
	rm -f tree

install: tree
	mkdir -p $(DESTDIR)$(PREFIX)/bin
	cp -f tree $(DESTDIR)$(PREFIX)/bin
	chmod 755 $(DESTDIR)$(PREFIX)/bin/tree

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/tree

.PHONY: clean install uninstall
