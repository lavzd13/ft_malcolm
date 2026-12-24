#include "../includes/main.h"

char *decToIP(unsigned int n)
{
    char *ip = malloc(16);
    if (!ip)
        return NULL;

    snprintf(ip, 16, "%u.%u.%u.%u",
        (n >> 24) & 0xFF,
        (n >> 16) & 0xFF,
        (n >> 8) & 0xFF,
        n & 0xFF);
    return ip;
}

char *resolve_hostname(char *hostname) {
    struct addrinfo addrinfo, *res, *rp;
    memset(&addrinfo, 0, sizeof(addrinfo));
    addrinfo.ai_family = AF_INET;
    addrinfo.ai_socktype = SOCK_STREAM;
    int h = getaddrinfo(hostname, NULL, &addrinfo, &res);
    if (h != 0) {
        fprintf(stderr, "ft_malcolm: getaddrinfo() failed\n");
        return NULL;
    }

    char *IP = malloc(16);
    char buf[16];
    if (!res) {
        fprintf(stderr, "ft_malcolm: malloc() failed\n");
        return NULL;
    }
    for (rp = res; rp != NULL; rp = rp->ai_next) {
        struct sockaddr_in *ipv4 = (struct sockaddr_in *)rp->ai_addr;
        if (inet_ntop(AF_INET, &ipv4->sin_addr, buf, sizeof(buf))) {
            memcpy(IP, buf, sizeof(buf));
            freeaddrinfo(res);
            return IP;
        }
        else {
            printf("FAILED\n");
            freeaddrinfo(res);
            free(IP);
            fprintf(stderr, "ft_malcolm: inet_ntop() failed\n");
            return NULL;
        }
    }
    freeaddrinfo(res);
    fprintf(stderr, "ft_malcolm: failed to resolve `%s`\n", hostname);
    return NULL;
}

int check_format(char *input_address, size_t len) {
    int num = 0;
    int alpha = 0;
    int dot = 0;
    for (size_t i = 0; i < len; i++) {
        if (ft_isdigit(input_address[i]))
            num = 1;
        else if (input_address[i] == '.')
            dot = 1;
        else if (ft_isalpha(input_address[i]))
            alpha = 1;
        else if (input_address[i] == '-')
            continue;
        else
            return -1;
    }
    if ((num && alpha && dot) || (!num && alpha && dot))
        return 2;
    else if (num && dot && !alpha)
        return 0;
    else if (num && !dot && !alpha)
        return 1;
    else
        return -1;
}

char *convertIP(char *input_address, int IP_format) {
    char *IP;
    if (IP_format < 0) {
        fprintf(stderr, "ft_malcolm: invalid format of IP address\n");
        return NULL;
    }
    else if (IP_format == 0)
        IP = input_address;
    else if (IP_format == 1) {
        int decimal = ft_atoi(input_address);
        if (decimal < 0) {
            fprintf(stderr, "ft_malcolm: decimal representation of IP must be unsigned int\n");
            return NULL;
        }
        IP = decToIP(decimal);
        if (!IP) {
            fprintf(stderr, "ft_malcolm: decToIp() failed\n");
            return NULL;
        }
    }
    else if (IP_format == 2) {
        IP = resolve_hostname(input_address);
        if (!IP)
            return NULL;
    }

    return IP;
}

void freeIP(char *IP, int format) {
    if (format != 0)
        free(IP);
}