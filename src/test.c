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
#include "xep-0115.h"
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
char	os_name[REGSTR_MAX];
char	os_version[REGSTR_MAX];

/* Local flags */
int 	f_bot_mode = 0;
int 	f_show_vers = 0;


static int
test_filters(void) {
	char ascii_string[] = "some text for testing\n"
	"characters and things, except newline (σ) (_👆_).\n"
	"\tThis\n\tis\nMore (_\r_)";
	filter_ascii_inplace(ascii_string, strlen(ascii_string));

	printf("\n---\n%s\n---\n", ascii_string);

	return 0;
}


static int
test_escape_xml(void) {
	const char *st = "Some escaping is needed & more stuff, it's great!\n";
	char *nst = escape_xml(st);
	if (!nst) {
		printf("test_escape_xml: FAILED\n");
		return 1;
	}

	printf("\n---\n%s\n-\n%s\n---\n", st, nst);
	free(nst);

	return 0;
}

static int
test_sha1sum(void)
{
	const char *test_str = "Here is a value!";
	const char *test_digest = "m4ncJbnWg1IKUGu5EL0gfVb00AU=";
	char buf[DIGEST_MAX];
	int encoded_len = sha1sum(buf, test_str);
	if (encoded_len <= 0) {
		printf("test_sha1sum: ERROR\n");
		return -1;
	}
	printf("SHASUM(%s): '%s' (%d)\n", test_str, buf, encoded_len);

	if (strncmp(test_digest, buf, strlen(test_digest)) != 0) {
		printf("INVALID DIGEST: actual: %s, calculated: %s\n",
			test_digest, buf);
		return -1;
	}

	printf("XEP-0115 VER (SHA1): '%s' (%s, %s)\n",
		xep_0115_ver, os_name, os_version);

	return 0;
}

int
main(int argc, char *argv[]) {

	(void)argc;
	(void)argv;

	compute_xep0115(NULL, NULL);

	test_escape_xml();
	test_filters();
	test_sha1sum();

	return 0;
}
