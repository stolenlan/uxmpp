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

#ifndef _UXMPP_H
#define _UXMPP_H 1

#define VER_MAJ	       "0"
#define VER_MIN	       "1"
#define VER_PNT	       "12"
#define VERSION	       VER_MAJ "." VER_MIN "." VER_PNT

#define REGSTR_MAX     256
#define STANZA_MAX     8192
#define DIGEST_MAX     64

enum err_code_t {
	RETURN_SUCCESS = 0,
	FAIL_GENERIC,
	FAIL_FIFO,
	FAIL_FIFO_JID,
	FAIL_FIFO_PATH,
	FAIL_IQ_ERROR
};

#define USAGE_STR \
"Usage: %s [-d] [-f] [-i in_fifo] [-j user_jid] [-m] [-n nickname]\n"\
"       [-o out_fifo] [-p password] [-r raw_stanza] [-t target_jid]\n"\
"       [-u u_seconds] [-v] COMMAND\n"

extern int	f_debug;
extern int	f_mdown;
extern int	f_usecs;
extern int	f_adult;
extern char	os_name[REGSTR_MAX];
extern char	os_version[REGSTR_MAX];

int	check_outpath(const char *path);
int	check_url(const char *c);

/** USER MUST FREE **/
char *	escape_xml(const char *src);

int	filter_ascii(char *dst, const char *src, size_t len);
int 	filter_ascii_inplace(char *string, size_t len);
int	get_fortune(char *fortune_out, int max);
int	get_jid_credentials(char *jid, char *password);
int	jid_get_local(char out[REGSTR_MAX], const char *jid);
int	parse_arg_str(char *buf, int n, ...);
int	parse_version_stanza(char *out, int len, const char *stanza_text);
int	pw_prompt(const char *prompt, char in_password[256]);
int	sha1sum(char *digest_out, const char *input);
void	sigpipe_supress(int signal);

#endif
