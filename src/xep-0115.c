#include <sys/utsname.h>
#include <stdio.h>
#include <string.h>

#include "uxmpp.h"
#include "xep-0115.h"

#define XEP_0115_NODE "https://github.com/stolenlan/uxmpp"

#define XEP_0115_STR_TPL \
"client/console/en/uxmpp " VERSION "<"\
"http://jabber.org/protocol/caps<"\
"http://jabber.org/protocol/disco#info<"\
"http://jabber.org/protocol/disco#items<"\
"http://jabber.org/protocol/muc<"\
"urn:xmpp:ping<"\
"urn:xmpp:time<"\
"urn:xmpp:dataforms:softwareinfo<"\
"ip_version<ipv4<"\
"os<%s<"\
"os_version<%s<"\
"software<uxmpp<software_version<" VERSION "<"

char xep_0115_node[XEP_0115_NODE_MAX];
char xep_0115_str[XEP_0115_STR_MAX];
char xep_0115_ver[XEP_0115_VER_MAX];

int compute_xep0115(const char *oname, const char *overs)
{
	struct utsname osinfo;
	if (uname(&osinfo) == 0) {
		snprintf(os_name, REGSTR_MAX, "%s", osinfo.sysname);
		snprintf(os_version, REGSTR_MAX, "%s", osinfo.release);
	}

	if (oname && strlen(oname))
		snprintf(os_name, REGSTR_MAX, "%s", oname);

	if (overs && strlen(overs))
		snprintf(os_version, REGSTR_MAX, "%s", overs);

	if (!strlen(os_name))
		snprintf(os_name, REGSTR_MAX, "%s", "Win98SE");

	if (!strlen(os_version))
		snprintf(os_version, REGSTR_MAX, "%s", "4.10.2222A");

	memset(xep_0115_node, '\0', XEP_0115_NODE_MAX);
	memset(xep_0115_str,  '\0',  XEP_0115_STR_MAX);
	memset(xep_0115_ver,  '\0',  XEP_0115_VER_MAX);

	snprintf(xep_0115_node, XEP_0115_NODE_MAX, "%s", XEP_0115_NODE);

	snprintf(xep_0115_str, XEP_0115_STR_MAX, XEP_0115_STR_TPL,
		os_name, os_version);

	return sha1sum(xep_0115_ver, xep_0115_str);
}
