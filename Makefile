PREFIX = /usr/local
MANPREFIX = $(PREFIX)/share/man
CFLAGS = -std=c99 -Wall -Wextra -pedantic -D_XOPEN_SOURCE=700

tree: main.c
	$(CC) $(CFLAGS) -o $@ main.c

clean:
	rm -f tree

install: tree
	mkdir -p $(DESTDIR)$(PREFIX)/bin
	cp -f tree $(DESTDIR)$(PREFIX)/bin
	chmod 755 $(DESTDIR)$(PREFIX)/bin/tree
	mkdir -p $(DESTDIR)$(MANPREFIX)/man1
	cp -f tree.1 $(DESTDIR)$(MANPREFIX)/man1
	chmod 644 $(DESTDIR)$(MANPREFIX)/man1/tree.1

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/tree
	rm -f $(DESTDIR)$(MANPREFIX)/man1/tree.1

.PHONY: clean install uninstall
