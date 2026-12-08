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

.PHONY: clean distclean install help \
	print-prefix print-manprefix print-prefix print-cc print-xflags \
	print-xlibs print-cflags print-ldflags

all:
	@make 	CC=$(CC) \
		DEBUG="$(DEBUG)" \
		MANPREFIX="$(MANPREFIX)" \
		PREFIX="$(PREFIX)" \
		XFLAGS="$(XFLAGS)" \
		XLIBS="$(XLIBS)" \
		-C src

clean:
	@make -C src $@
	rm -f valgrind-*
	rm -f vgcore.*
	rm -f *.core
	rm -f ktrace.out

distclean: clean
	rm -f Makefile .Makefile*

install:
	@make	CC=$(CC) \
		DEBUG="$(DEBUG)" \
		MANPREFIX="$(MANPREFIX)" \
		PREFIX="$(PREFIX)" \
		XFLAGS="$(XFLAGS)" \
		XLIBS="$(XLIBS)" \
		-C src $@

print-cc:
	@echo $(CC)

print-cflags:
	@echo "$(XFLAGS) $(CFLAGS)"

print-ldflags:
	@echo "$(XLIBS) $(LDFLAGS)"

print-manprefix:
	@echo $(MANPREFIX)

print-prefix:
	@echo $(PREFIX)

print-xflags:
	@echo $(XFLAGS)

print-xlibs:
	@echo $(XLIBS)

help:
	@echo
	@echo "UXMPP Makefile Help"
	@echo "----------------------------------------------------------------"
	@echo
	@echo "make                   Build uxmpp"
	@echo "make memtest           Build, and run in debug mode using"
	@echo "                       valgrind on linux, or ktrace on OpenBSD."
	@echo "make test              Run basic tests."
	@echo "make clean             Clean object, build + temporary files."
	@echo "make distclean         As with clean, but additionally remove"
	@echo "                       any files created by configure."
	@echo
	@echo "make print-cc          Print value of CC"
	@echo "make print-cflags      Print value of CFLAGS"
	@echo "make print-ldflags     Print value of LDFLAGS"
	@echo "make print-manprefix   Print value of MANPREFIX"
	@echo "make print-prefix      Print value of PREFIX"
	@echo "make print-xflags      Print value of XFLAGS  (Custom CFLAGS)"
	@echo "make print-xlibs       Print value of XLIBS   (Custom LDFLAGS)"
	@echo

test:
	@make CC=$(CC) XFLAGS="$(XFLAGS)" XLIBS="$(XLIBS)" \
		DEBUG="-g -D_UXMPP_DEBUG=1" -C src $@
	@src/test
