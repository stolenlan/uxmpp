# Copyright (c) 2026 Tyler Anderson <achaean@sinelabs.ca>
#
# Permission to use, copy, modify, and distribute this software for any
# purpose with or without fee is hereby granted, provided that the above
# copyright notice and this permission notice appear in all copies.
#
# THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
# WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
# MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
# ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
# WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
# ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
# OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.


.PHONY: test memtest clean distclean install help \
	print-prefix print-manprefix print-prefix \
	print-cc print-xflags print-xlibs

all:
	@make CC=$(CC) \
		XFLAGS="$(XFLAGS)" \
		XLIBS="$(XLIBS)" \
		DEBUG="$(DEBUG)" -C src

distclean: clean
	rm -f Makefile

clean:
	@make -C src $@
	rm -f valgrind-*
	rm -f vgcore.*
	rm -f *.core
	rm -f ktrace.out

install:
	@make	CC=$(CC) \
		XFLAGS="$(XFLAGS)" \
		XLIBS="$(XLIBS)" \
		DEBUG="$(DEBUG)" \
		PREFIX="$(PREFIX)" \
		MANPREFIX="$(MANPREFIX)" \
		-C src $@

print-prefix:
	@echo $(PREFIX)

print-manprefix:
	@echo $(MANPREFIX)

print-cc:
	@echo $(CC)

print-xflags:
	@echo $(XFLAGS)

print-xlibs:
	@echo $(XLIBS)


help:
	@echo "Uxmpp Build Help"
	@echo "----------------------------------------------------------------"
	@echo
	@echo "make memtest         Build, and run in debug mode using"
	@echo "                     valgrind on linux, or ktrace on OpenBSD."
	@echo "make test            Run basic tests."
	@echo "make clean           Clean object, build, and temporary files."
	@echo "make distclean       As with make clean, but additionally."
	@echo "                     remove any files created by configure."
	@echo "make print-<var>     Portable access to variables"
	@echo