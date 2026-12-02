/*
 * Copyright (c) 2026 Tyler Anderson <achaean@sinelabs.ca>
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <strophe.h>

#include "util.h"
#include "uxmpp.h"
#include "xep-0115-ver.h"
#include "bot.h"
#include "disco.h"
#include "ping.h"
#include "sendraw.h"

#define CMDLEN_MAX 256
#define COL_WIDTH 12

char *__progname;

/* extern (global) flags */
int	f_debug	= 0;		/* Debug Flag */
int 	f_mdown = 0;		/* Markup with markdown... */
int	f_usecs	= 60000;	/* uSeconds */
int	f_adult = 0;

/* Local flags */
int 	f_bot_mode = 0;
int 	f_show_vers = 0;


static int
test_filters(void) {
	char ascii_string[] = "This is a test of some\n"
	"characters and things, except newline (σ) (_👆_) yeah.\n"
	"\tThis\n\tis\nMore things (_\r_)";
	filter_ascii_inplace(ascii_string, strlen(ascii_string));

	printf("\n---\n%s\n---\n", ascii_string);

	return 0;
}


static int
test_escape_xml(void) {
	const char *st = "Here is a thing & more stuff, it's great!\n";
	char *nst = escape_xml(st);
	if (!nst) {
		printf("test_escape_xml: FAILED\n");
		return 1;
	}

	printf("\n---\n%s\n-\n%s\n---\n", st, nst);
	free(nst);

	return 0;
}

int
main(int argc, char *argv[]) {

	(void)argc;
	(void)argv;

	test_escape_xml();
	test_filters();

	return 0;
}
