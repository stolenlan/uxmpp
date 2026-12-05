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

#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <termios.h>
#include <ctype.h>
#include <netdb.h>
#include <openssl/evp.h>
#include <strophe.h>

#include "color.h"
#include "util.h"
#include "uxmpp.h"

int
check_outpath(const char *path)
{
	struct stat st;
	if (stat(path, &st) != 0) {
		return 0;
	}

	if (S_ISDIR(st.st_mode) 
		&& (st.st_mode&S_IRUSR)
		&& (st.st_mode&S_IWUSR)
		&& (st.st_mode&S_IXUSR))
		return 1;

	return 0;
}

int
check_url(const char *hostname)
{
	struct addrinfo hints, *res;
	int status;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_UNSPEC; /* AF_INET | AF_INET6 */
	hints.ai_socktype = SOCK_STREAM;
	
	dbgout("check_url %s: ", hostname);
	if ((status = getaddrinfo(hostname, "", &hints, &res)) != 0) {
		dbgout("getaddrinfo: %s\n", gai_strerror(status));
		return 1;
	}

	struct addrinfo *p;
	for (p = res; p != NULL; p = p->ai_next) {
		dbgout("VALID\n");
		freeaddrinfo(res); // Free the linked list
		return 0;
	}
	dbgout("INVALID\n");
	freeaddrinfo(res); // Free the linked list

	return 1;
}

char *
escape_xml(const char *src)
{
	const char *p = src;
	char c, *o = NULL;


	size_t newlen = strlen(src)+1;

	static const char *esc_char = "&<>\"'\0";
	static const char *esc_repl[] = {
		"&amp;", "&lt;", "&gt;", "&quot;", "&apos;", NULL
	};

	while ( (c = *p++)) {
		char *ecp = strchr(esc_char, c);
		if (ecp)
			newlen += strlen(esc_repl[ecp-esc_char])-1;
	};

	char *out = malloc(newlen);
	if (!out) {
		fprintf(stderr, "escape_xml: FAILED TO ALLOCATE MEMORY\n");
		return NULL;
	}

	memset(out, '\0', newlen);
	p = src;
	o = out;

	while ( (c = *p++)) {
		char *ecp = strchr(esc_char, c);
		if (ecp) {
			int idx = ecp-esc_char;
			size_t replen = strlen(esc_repl[idx]);
			memcpy(o, esc_repl[idx], replen);
			o += replen;
		} else {
			*o++ = c;	
		}
	};

	return out;
}

int
filter_ascii(char *dst, const char *src, size_t len)
{
	char c;
	size_t i;
	const char *p = src;
	/* Strip all non-printables */
	for (i = 0; (c = *p) && i < len; p++)
		if ((c > 0x1f && c < 0x7e) || (c > 0x08 && c < 0x0d))
			dst[i++] = c;

	return i;
}

int
filter_ascii_inplace(char *string, size_t len)
{
	char c, buf[len];
	size_t i;
	const char *p = string;
	memset(buf, '\0', len);

	/* Strip all non-printables */
	for (i = 0; (c = *p) && i < len; p++)
		if ((c > 0x1f && c < 0x7e) || (c > 0x08 && c < 0x0d))
			buf[i++] = c;
	buf[i] = '\0';

	strncpy(string, buf, len);

	return i;
}

int
get_fortune(char *fortune_out, int max)
{

	static const char  *fpaths[] = {
		"/usr/games/fortune",
		"/usr/bin/fortune",
		"/usr/local/bin/fortune",
		NULL
	};
	
	const char *fpath = fpaths[0];
	for (int i = 1; i < 5 && fpath; fpath = fpaths[i++])
		if (access(fpath, X_OK) == 0) break;

	if (!fpath) {
		fprintf(stderr, "fortune not found\n");
		return 1;
	}

	int pfd[2];
	if(pipe(pfd) == -1) {
		printf("Error creating pipe\n");
		return 0;
	}

	int pid = fork();
	if(pid == -1) {
		fprintf(stderr, "Error while forking around\n");
		perror(NULL);
		return 0;
	}

	char opts[16];
	memset(opts, '\0', 16);
	if (f_adult)
		snprintf(opts, 16, "-o");
	else
		snprintf(opts, 16, "-l");

	if(pid == 0) {
		close(pfd[0]);
		char *args[] = {
			"fortune",
			opts,
			NULL
		};

		dup2(pfd[1], STDOUT_FILENO);
		execve(fpath, args, NULL);

		close(pfd[1]);
		return 1;
	}
	
	close(pfd[1]);
	char buf[max];
	memset(buf, '\0', max);
	read(pfd[0], buf, max-1);
	close(pfd[0]);
	int status;
	waitpid(pid, &status, 0);

	snprintf(fortune_out, max, "%s", buf);
	filter_ascii_inplace(fortune_out, max);
	
	return status;
}

int
get_jid_credentials(char *jid, char *password)
{
	if (!jid || !password)
		return 0;

	if (!strlen(jid)) {
		const char *env_jid = getenv("XMPP_JID");
		if (env_jid)
			snprintf(jid, REGSTR_MAX, "%s", env_jid);
	}

	if (!strlen(jid)) {
		fprintf(stderr, "Missing JID: use -j or set the XMPP_JID "
			"environment variable.\n");
		return 0;
	}

	if (!strlen(password)) {
		const char *env_password = getenv("XMPP_PASSWORD");
		if (env_password)
			snprintf(password, REGSTR_MAX, "%s", env_password);
	}

	if (!strlen(password))
		if (!pw_prompt("Password: ", password))
			return 0;

	if (!strlen(jid)) {
		fprintf(stderr, "Invalid or missing credentials.\n");
		return 0;
	}

	return 1;
}

int  jid_get_local(char out[REGSTR_MAX], const char *jid)
{
	xmpp_ctx_t *ctx = xmpp_ctx_new(NULL, NULL);
	const char *node = xmpp_jid_node(ctx, jid);
	snprintf(out, REGSTR_MAX, "%s", node);
	xmpp_free(ctx, (void *)node);
	xmpp_ctx_free(ctx);

	return (int)strlen(out);
}

int 
parse_arg_str(char *buf, int n, ...)
{
	/* TODO: Handle quoted/escaped arguments */
	va_list ap;
	va_start(ap, n);

	int i = 0;
	char **p, *buf_p = buf;

	/* Strip leading space... */
	for (; *buf_p && isspace(*buf_p); buf_p++);

	for(i = 0; i < n && *buf_p; i++) {
		p = va_arg(ap, char **);
		*p = buf_p;

		/* seek through all non-space characters */
		for (;*buf_p && !isspace(*buf_p); buf_p++);

		/* seek and replace all space chars up to the next non-space */
		for (; *buf_p && isspace(*buf_p); buf_p++)
			*buf_p = '\0';
	}

	va_end(ap);

	return i;
}

int
parse_version_stanza(char *out, int len, const char *stanza_text)
{
	char *name = NULL,*vers = NULL,*os = NULL;

	xmpp_ctx_t *ctx = xmpp_ctx_new(NULL, NULL);
	xmpp_stanza_t *stanza = xmpp_stanza_new_from_string(ctx, stanza_text);

	xmpp_stanza_t *query = xmpp_stanza_get_child_by_ns(stanza,
		"jabber:iq:version");
	if (!query)
		return 1;

	xmpp_stanza_t *sname = xmpp_stanza_get_child_by_name(query, "name");
	xmpp_stanza_t *svers = xmpp_stanza_get_child_by_name(query, "version");
	xmpp_stanza_t *sos   = xmpp_stanza_get_child_by_name(query, "os");

	if (sname)
		name = xmpp_stanza_get_text(sname);
	if (svers)
		vers = xmpp_stanza_get_text(svers);
	if (sos)
		os = xmpp_stanza_get_text(sos);

	if (os)
		snprintf(out, len, "%s-%s (%s)", name, vers, os);
	else
		snprintf(out, len, "%s-%s", name, vers);

	xmpp_free(ctx, name);
	xmpp_free(ctx, vers);
	xmpp_free(ctx, os);

	xmpp_stanza_release(stanza);
	xmpp_ctx_free(ctx);

	return 0;
}

int
pw_prompt(const char *prompt, char in_password[REGSTR_MAX])
{
	char *in_password_p, *buf_p, buf[REGSTR_MAX];
	struct termios oldt, newt;
	if (tcgetattr(STDIN_FILENO, &oldt) == -1) {
		fprintf(stderr,
			"ERROR: failed to setup the password prompt.\n");
		return 0;
	}

	newt = oldt;
	newt.c_lflag &= ~ECHO;

	if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) == -1) 
		return 0;

	memset(buf, '\0', REGSTR_MAX);

	printf("%s", prompt);
	
	fgets(buf, REGSTR_MAX-1, stdin);
	
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

	buf_p = buf;

	memset(in_password, '\0', REGSTR_MAX);
	in_password_p = in_password;
	
	for (char c = *buf_p; c && c != '\n'; c  = *(++buf_p))
		*in_password_p++ = c;
	*in_password_p = '\0';
	putchar('\n');

	return 1;
}

int
sha1sum(char *digest_out, const char *input)
{
	unsigned char digest[EVP_MAX_MD_SIZE];
	unsigned int digest_len = 0;

	char base64[4 * ((EVP_MAX_MD_SIZE +2) / 3) +1];

	EVP_MD_CTX *ctx = EVP_MD_CTX_new();
	if (!ctx)
		return 1;

	if (EVP_DigestInit_ex(ctx, EVP_sha1(), NULL) != 1 ||
		EVP_DigestUpdate(ctx, input, strlen(input)) != 1 ||
		EVP_DigestFinal_ex(ctx, digest, &digest_len) != 1) {
		EVP_MD_CTX_free(ctx);
		return 1;
	}
	EVP_MD_CTX_free(ctx);

	int encoded_len = EVP_EncodeBlock(
		(unsigned char *)base64, digest, (int)digest_len);
	if (encoded_len < 0) {
		fprintf(stderr, "ERROR calculating sha1 digest\n");
		return encoded_len;
	}


	snprintf(digest_out, encoded_len+1, "%s", base64);

	return encoded_len;
}

void
sigpipe_supress(int signal)
{
	if (signal != SIGPIPE)
		return;
	dbgout("RECEIVED SIGPIPE (%d): ignoring...\n", signal);
}
