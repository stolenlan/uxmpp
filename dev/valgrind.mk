MEMTEST_CHANNEL?=sinelabs@conference.xmpp.sinelabs.ca
MAKE_HELP_TEXT+=make valgrind\
\n  Run uxmpp under valgrind using the bot command connecting to\
\n  MEMTEST_CHANNEL (default: $(MEMTEST_CHANNEL))
CLEAN+=valgrind-bot.log vgcore.*

.PHONY: valgrind

valgrind: clean
	# This is still mostly just a joke...
	# TODO: Real tests.
	@make CC=$(CC) XFLAGS="$(XFLAGS)" XLIBS="$(XLIBS)" \
		DEBUG="-g -D_UXMPP_DEBUG=1" -C src
	valgrind --show-leak-kinds=all \
		--leak-check=full \
		--track-origins=yes \
		--log-file=valgrind-bot.log \
		src/uxmpp \
		-t $(MEMTEST_CHANNEL) \
		-f ${HOME}/xmpp \
		-mdn abott bot
