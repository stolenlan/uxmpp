MEMTEST_CHANNEL?=sinelabs@conference.xmpp.sinelabs.ca
MAKE_HELP_TEXT+=make ktrace\
\n  Run a ktrace on uxmmpp using the bot command connecting to\
\n  MEMTEST_CHANNEL (default: $(MEMTEST_CHANNEL))
CLEAN+=ktrace.out

.PHONY: ktrace

ktrace: clean
	# This is still mostly just a joke...
	# TODO: Real tests.
	@make CC=$(CC) XFLAGS="$(XFLAGS)" XLIBS="$(XLIBS)" \
		DEBUG="-g -D_UXMPP_DEBUG=1" -C src
	MALLOC_OPTIONS=DCV ktrace -tu src/uxmpp \
		-t sinelabs@conference.xmpp.sinelabs.ca \
		-f ${HOME}/xmpp \
		-mdn abott bot
	kdump -u malloc -f ./ktrace.out
