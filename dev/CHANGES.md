# UXMPP Changes

Version 0.1.12

- I am procrastinating: still fiddling with the configure/build system,
  time to get back on track...
- Change the make memtest target to reflect tool availability, now the
  configure script dynamically adds support for valgrind or ktrace
  depending on availability.
- Allow system-dependent Makefiles in dev/Makefile.$(uname -s).mk to
  define what other files are included instead of ./configure forcing
  dev/util.mk --> This way bespoke OS's may be supported with an entirely
  different build system.

---

Version 0.1.11

- Added print-(c/ld)flags to top-level Makefile
- Still messing with configure/build, maybe I'm done now

---

Version 0.1.10

- I felt I needed to add support for gnu style arguments for the configure
  script. So that's what I did.
- More tweaks to configure/build, time to stop messing with it now...

---

Version 0.1.9

- Cleanup bot shutdown: remove the `xmpp_handler_add` from `spawn_bot`,
  when `stop_bot` is called the corresponding `bot_ctx_t` pointer
  are `free`'d immediately after sending and unavailable-presence stanza;
  handlers defined using it will exhibit undefined behaviour. Additionally
  if stop_bot is called on the seed bot, `xmpp_handler_delete` will be
  called for `cb_presence`, just prior to sending it's corresponding
  unavailability.
- Use an actual id instead of the JID when sending the unavailable
  presence.
- Add an id handler to facilitate graceful /part of spawned bots.
- Move `CHANGES.md` to `dev(elopment)/`
- I've decided to switch back... Again with the function body open bracket
  below the definition line (style-only change).
- Add pkg-config as a build requirement.
- Lean in to the configure script, update it to actually configure the
  project across platforms.

---

Version 0.1.8

- Instead of defining the XEP-0115 version string at build, compute it at
  runtime, along with the operating system name and version.
- Update configure, add support for actually detecting the compiler.

---

Version 0.1.7

- Add support to automatically authorize presence subscriptions.
- Move the top-level `Makefile` to `dev/Makefile.<os_name>.mk`, TL
  `Makefile` to `.gitignore`, and have configure copy it into place.
- Move most utility definitions/functions from `util.h`/`c` to
  `uxmpp.h`/`c`. `util.o` should be reserved for system items not directly
  related to XMPP.
- Tidy `bot.c` some more.

---

Version 0.1.6

- Harden input/output handling.  For now, strip non-printable ASCII.
- Update get_fortune to `filter_ascii_inplace` the resulting output.
- Filter all input to bot/cmd processing using `filter_ascii_inplace`
- Add `unblock_fifo` function to be called during bot shutdown (if FIFOs
  are being read by the applicable threads), to give the program time to
  cleanup & free the applicable memory.

---

Version 0.1.5

- Version bump
- Small changes to top-level Makefile l/bmemtest

---

Version 0.1.4

- Correct bot command handler so that an empty command returns help
  instead of a fortune.
- Add feedback to in-band version function.
- Fix version CLI and IBB, so that the caller can determine if the
  applicable returned IQ was an error or not.
- Move changelog from README.md to CHANGES.md
- Clean up in-band bot help.

---

Version 0.1.3

- Version bump to trigger other clients recalc of entity caps version hash
- Operators MUC join is now working... Not sure if it's because I added
  additional version information, corrected the node/vers string value, or
  changed the client type to console?
- Time to stop procrastinating, and configure the bot to join a series of
  busy MUCs, pull entity caps/metadata, message frequency etc. for the
  purposes of identifying potential spam across applicable federated svcs.
- Update bot.c, give up and use malloc when allocating strings for fifos
  and other bot metadata.

---

Version 0.1.2

- Added software version data to the initial entity caps string, and
  updated xep-0115-ver-gen.c accordingly.
- The operators MUC is not required for this bot, but I'm very curious
  what is going on there... I could ask, but where's the fun in that?

---

Version 0.1.1

- Drop #bot from the applicable XEP_0115 node value, as the local part
  must be used to delineate the version hash.
- Still cannot connect to the operators MUC. Not sure what protocol
  support is required.

---

Version 0.1.0

- Fix issue with the XEP_0115 response in bot.c, added a def for the
  applicable node value so that if I need to change it again, this doesn't
  happen...
- Tidy up some snprintf statements for clarity.

---

Version 0.0.13

- Fine! I don't want to but it looks like I need to use malloc here
  instead of trying to shoehorn a static singleton instance of a disco
  context object, now a new request allocates a context that is kept
  until the request is resolved by libstrophe.
  + TODO: implement cleanup timer when request goes out, if server/strophe
    don't complete within the allotted time, return an error..
- Add lmemtest and bmemtest for memory testing on Linux, and BSD
  respectively.

---

Version 0.0.12

- Refactor bot.c --> The way the bot was launched didn't clearly
  facilitate multiple independent instances.
- use sigaction instead of signal.
- Trap/ignore SIGPIPE to facilitate profiling with valgrind --> valgrind
  uses a pipe to communicate with the running program, as a result
  valgrind will report memory errors caused by itself.

---

Version 0.0.11

- Added support to query version from both the main utility, and from the
  in-band bot interface.
- Updated sendraw.c/h

---

Version 0.0.10

- Update disco.c add display_disco_info_addrs() helper to tidy up the
  recursive loop.
- Update README.md
- Add support (sendraw.h/c) to send arbitrary stanzas over an existing
  connection.
- Remove `/bin/sh` from the unveil call, popen() is not being used to call
  fortune any longer.

---

Version 0.0.9

- Move/Update the README --> README.md for the GitHubs.
- Version Bump before starting on the spambot

---

Version 0.0.8

- Project added to GitHub
- Updated the applicable entity capabilities presence node attribute to
  a FQDN (apparently, a few MUCs require it). Until I get around to a
  home page on sinelabs.ca, the node attribute corresponds to the
  github project page.

---

Version 0.0.7

- Move bot.sh to the scripts/ directory, and update it to start uxmpp, and
  immediately begin reading the applicable fifos
- Code cleaning, and memory verification pass
- Many small changes, bot is now functional, and can perform a couple of
  useful tasks.

---

Version 0.0.6

- Streamline the process of generating the XEP-0115 version string that
  corresponds to the disco#info response.  NOTE: if the disco#info
  response in bot.c is changed, xep-0115-ver-gen.c needs to be updated
  such that the canonicalized feature string corresponds accordingly.
- Move source files into src directory.
- Reinstate support to automatically generate applicable FIFOs when only
  the -f option is provided.

---

Version 0.0.5

- Change default mucbot behaviour so that by default fifo's are not
  created.
- Many small changes, refactors etc. as the project takes shape
- Added xmpp ping support (basic)
- Updated bot.c to support xmpp ping, version, and disco.

---

Version 0.0.2

- Add basic xmpp "bot" currently via mucbot command.  FIFOs are created
  and can be used to interact with a given MUC.
- Many other small changes.

---

Version 0.0.1 - Initial Commit

- Frame in project, and implement a basic disco request

---

## Misc NOTES
```c
// #pragma GCC diagnostic push
// #pragma GCC diagnostic ignored "-Wformat-truncation"
// #pragma GCC diagnostic pop
```
