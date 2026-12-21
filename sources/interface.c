#include "../includes/main.h"

interface_info_t *find_interface(interface_info_t    *interface) {
    struct ifaddrs *ifaddr;

    if (getifaddrs(&ifaddr) == -1) {
        fprintf(stderr, "ft_malcolm: getifaddrs() failed\n");
        return NULL;
    }

    for (struct ifaddrs *ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
        if (ifa->ifa_addr == NULL)
            continue;
        if (ifa->ifa_addr->sa_family == AF_PACKET) {
            struct sockaddr_ll *addr = (struct sockaddr_ll *)ifa->ifa_addr;
            if ((ifa->ifa_flags & IFF_UP) && (ifa->ifa_flags & IFF_RUNNING) && !(ifa->ifa_flags & IFF_LOOPBACK)) {
                printf("Found available interface: %s\n", ifa->ifa_name);
                interface->index = if_nametoindex(ifa->ifa_name);
                for (int i = 0; i < addr->sll_halen; i++) {
                    interface->MAC[i] = addr->sll_addr[i];
                }
                freeifaddrs(ifaddr);
                return interface;
            }
        }
    }

    freeifaddrs(ifaddr);
    fprintf(stderr, "ft_malcolm: no interface found\n");
    return NULL;
}