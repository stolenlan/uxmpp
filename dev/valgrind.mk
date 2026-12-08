.PHONY: memtest

memtest: clean
	# This is still mostly just a joke...
	# TODO: Real tests.
	@make CC=$(CC) XFLAGS="$(XFLAGS)" XLIBS="$(XLIBS)" \
		DEBUG="-g -D_UXMPP_DEBUG=1" -C src
	valgrind --show-leak-kinds=all \
		--leak-check=full \
		--track-origins=yes \
		--log-file=valgrind-bot.log \
		src/uxmpp \
		-t sinelabs@conference.xmpp.sinelabs.ca \
		-f ${HOME}/xmpp \
		-mdn abott bot
