#include "ft_ping.h"

#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

/*
** brief: Resolve a hostname or IPv4 literal into a t_host (forward lookup only).
**
** @param host  Hostname or IPv4 string to resolve (must be non-empty).
** @param dst   Output structure filled on success (must be non-NULL).
**
** @return 0 on success, -1 if host is missing, invalid, or unresolvable.
*/
int	host_to_ipv4(const char *host, t_host *dst)
{
	struct addrinfo		hints;
	struct addrinfo		*res;

	if (!host || !host[0] || !dst)
		return (-1);
	memset(dst, 0, sizeof(*dst));
	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_RAW;
	hints.ai_protocol = IPPROTO_ICMP;
	if (getaddrinfo(host, NULL, &hints, &res) != 0)
		return (-1);
	dst->hostname = host;
	dst->addr = *(struct sockaddr_in *)res->ai_addr;
	if (!inet_ntop(AF_INET, &dst->addr.sin_addr, dst->ip_str, sizeof(dst->ip_str)))
	{
		freeaddrinfo(res);
		return (-1);
	}
	freeaddrinfo(res);
	return (0);
}
