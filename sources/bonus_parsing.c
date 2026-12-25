#include "../includes/main.h"


void freeIP(char *IP, int format) {
    if (format != 0)
        free(IP);
}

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
    if (!ft_isalnum(input_address[0]))
        return -1;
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

int check_flag(char *arg) {
    printf("FOUND FLAG: %s\n", arg);
    if (!ft_strncmp(arg, "--help", sizeof(arg)))
        return 15; // 15 means we found flag
    else if (!ft_strncmp(arg, "-h", sizeof(arg)))
        return 15;
    else if (!ft_strncmp(arg, "--force", sizeof(arg)))
        return 15;
    else if (!ft_strncmp(arg, "-f", sizeof(arg)))
        return 15;
    else
        return 0;
}

int check_input(char *arg, int index, int argc) {
    if (arg[0] == '-' && (index == 1 || index == (argc - 1)))
        return check_flag(arg);
    return 0;
}

int check_args(char **argv, int argc) {
    // int order = 0;
    // int flag = 0;
    for (int i = 1; i < argc; i++) {
        check_input(argv[i], i, argc);
        if (i % 2 != 0) {
            if (!parse_IP(argv[i]))
                return 1;
        }
        else {
            if (!parse_MAC(argv[i]))
                return 1;
        }
    }
    return 0;
}