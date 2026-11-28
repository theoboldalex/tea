PREFIX = /usr/local
MANPREFIX = $(PREFIX)/share/man
CFLAGS = -std=c99 -Wall -Wextra -pedantic -D_XOPEN_SOURCE=700

tea: main.c
	$(CC) $(CFLAGS) -o $@ main.c

clean:
	rm -f tea

install: tea
	mkdir -p $(DESTDIR)$(PREFIX)/bin
	cp -f tea $(DESTDIR)$(PREFIX)/bin
	chmod 755 $(DESTDIR)$(PREFIX)/bin/tea
	mkdir -p $(DESTDIR)$(MANPREFIX)/man1
	cp -f tea.1 $(DESTDIR)$(MANPREFIX)/man1
	chmod 644 $(DESTDIR)$(MANPREFIX)/man1/tea.1

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/tea
	rm -f $(DESTDIR)$(MANPREFIX)/man1/tea.1

.PHONY: clean install uninstall
