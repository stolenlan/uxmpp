# Utilities for XMPP

```text
 _   _  __  __  _ __ ___    _ __    _ __ 
| | | | \ \/ / | '_ ` _ \  | '_ \  | '_ \
| |_| |  >  <  | | | | | | | |_) | | |_) |
 \__,_| /_/\_\ |_| |_| |_| | .__/  | .__/
        Utilities for XMPP |_|     |_|
==========================================
```

## Description

This project consists of a suite of tools intended to test, configure,
troubleshoot, and generally use XMPP services in a way that is familiar
for those working on an given POSIX system. FIFOs corresponding to various
services, protocols, and features may optionally be created to simplify
the process of working with and testing new implementations using other
standard \*NIX tools.

The original motivation for this project was to investigate, and ideally
implement an effective independent/sovereign XMPP spam mitigation system
for federated XMPP servers while keeping general purpose use in mind.

## Project Goals

Apart from the overall direction, the following general goals apply:

- **Code is clear, easy to reason about, and maintain.**
- Utilities and functions should be applicable to general use cases.
- Contribute to the wider XMPP protocol through feature tests and
  reference implementations for various XEPs.

## Building and Installation

Tested on OpenBSD, and Linux. The "build system" is `make`, and a shell
script.

The `configure` script checks to see if there is a Makefile corresponding
to the OS name, (as with `uname -s`) eg. `dev/Makefile.$(uname -s).mk`,
then performs some basic environment tests, and adds library/other build
flags according to the corresponding pkg-config module. Further build
customization may be done by editing variables above the
`# UXMPP_CONFIGURE` line in the applicable `Makefile.xyz.mk`.

See `./configure --help`, and after configuration is done: `make help` for
additional options.

### Dependencies

- `clang | GCC`
- `BSD | GNU make`
- `pkg-config`
- `libstrophe(-dev)`
- `libcrypto(-dev)`

### (Open)BSD:

```shell

$ ./configure && \
  make && \
  make install # As root

```

### Linux:

```shell

$ ./configure && \
  make && \
  sudo make install

```

### Windows:

**Install BSD or Linux, be liberated, rejoice, then...**

```shell

$ ./configure && \
  make && \
  make install # As root

```

## AI Code(ing Agents)

> AI has not been used in the production of this software.

A tool like many others, I could say a great deal regarding AI and it's
implications, instead I would like to say: I'm not judging anyone for the
responsible use of generative AI, rather simply:
this is not the place for it.

see: [Don't be a Meat Proxy](https://meatproxy.me "Hilarious, and accurate.").
