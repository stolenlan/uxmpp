#ifndef _XEP0115_H
#define _XEP0115_H 1

#include "uxmpp.h"

#define XEP_0115_NODE_MAX	1024
#define XEP_0115_STR_MAX	2048
#define XEP_0115_VER_MAX	64

extern char xep_0115_node[XEP_0115_NODE_MAX];
extern char xep_0115_str[XEP_0115_STR_MAX];
extern char xep_0115_ver[XEP_0115_VER_MAX];

int compute_xep0115(const char *oname, const char *overs);

#endif
