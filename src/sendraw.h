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

#ifndef _RAWSEND_H
#define _RAWSEND_H 1

#include <strophe.h>

typedef struct {
	xmpp_conn_t *conn;
	const char *target;
	char *result;
	int result_max;
	void *ref;
	int status;
} sendraw_ctx_t;

/* Send a raw iq stanza, using an id_handler - Use only if id */
void	send_id_rawiq_prepare(sendraw_ctx_t *rsctx, xmpp_handler hdl);
int	send_rawiq_id(const char *jid,
		const char *password,
		const char *target,
		char *result,
		int result_max);

#endif
