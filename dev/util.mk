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

CLEAN+=*.core

_HELP_TEXT=\
\nUXMPP Makefile Help\
\n----------------------------------------------------------------\
\nmake                   Build uxmpp\
\nmake test              Run basic tests.\
\nmake clean             Clean object, build + temporary files.\
\nmake distclean         As with clean, and any files from ./configure\
\nmake print-cc          Print value of CC\
\nmake print-cflags      Print value of CFLAGS\
\nmake print-ldflags     Print value of LDFLAGS\
\nmake print-manprefix   Print value of MANPREFIX\
\nmake print-prefix      Print value of PREFIX\
\nmake print-xflags      Print value of XFLAGS  (Custom CFLAGS)\
\nmake print-xlibs       Print value of XLIBS   (Custom LDFLAGS)\
\n$(MAKE_HELP_TEXT)

.PHONY: clean distclean install help \
	print-prefix print-manprefix print-prefix print-cc print-xflags \
	print-xlibs print-cflags print-ldflags

all:
	@if [ "$$(uname -s)" != "$(CONFIGURED_OS)" ]; then \
		echo -e "\nINVALID OS/CONFIGURATION: re-run ./configure\n"; \
		exit 1; \
	fi
	@make	CC=$(CC) \
		DEBUG="$(DEBUG)" \
		MANPREFIX="$(MANPREFIX)" \
		PREFIX="$(PREFIX)" \
		XFLAGS="$(XFLAGS)" \
		XLIBS="$(XLIBS)" \
		-C src

clean:
	@make -C src $@
	rm -f $(CLEAN)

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
	@echo -e "$(_HELP_TEXT)"

test:
	@make CC=$(CC) XFLAGS="$(XFLAGS)" XLIBS="$(XLIBS)" \
		DEBUG="-g -D_UXMPP_DEBUG=1" -C src $@
	@src/test
