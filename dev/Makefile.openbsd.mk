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

CC=clang

PREFIX?=/usr/local
MANPREFIX?=/usr/local/man
P_FORTUNE?=/usr/games/fortune

all:
	@make CC=$(CC) DEBUG=$(DEBUG) -C src

.PHONY: clean distclean install lmemtest bmemtest test

distclean: clean
	rm -f Makefile

clean:
	@make -C src $@
	rm -f valgrind-*.log
	rm -f vgcore.*
	rm -f *.core
	rm -f ktrace.out

install:
	@make	CC=$(CC) \
		DEBUG=$(DEBUG) \
		PREFIX=$(PREFIX) \
		MANPREFIX=$(MANPREFIX) \
		-C src $@

memtest: clean
	@make CC=$(CC) DEBUG="-g -D_UXMPP_DEBUG=1" -C src
	MALLOC_OPTIONS=DCFGVS ktrace -tu src/uxmpp \
		-t sinelabs@conference.xmpp.sinelabs.ca \
		-zmn abott bot
	kdump -u malloc -f ./ktrace.out

test:
	@make CC=$(CC) DEBUG="-g -D_UXMPP_DEBUG=1" -C src $@
	MALLOC_OPTIONS=DCFGVS ktrace -tu src/test
# 	kdump -u malloc -f ./ktrace.out
