#ifndef _XEP0115_H
#define _XEP0115_H 1

#include "uxmpp.h"

#define _0115_NODE_MAX	1024
#define _0115_STR_MAX	2048
#define _0115_VER_MAX	64

extern char xep_0115_node[_0115_NODE_MAX];
extern char xep_0115_str[_0115_STR_MAX];
extern char xep_0115_ver[_0115_VER_MAX];

int compute_xep0115(const char *oname, const char *overs);

#endif
