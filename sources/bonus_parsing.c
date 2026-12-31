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
        fprintf(stderr, "ft_malcolm: getaddrinfo: %s\n", gai_strerror(h));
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

long long check_limits(char *input_address) {
    if (ft_strlen(input_address) > 10)
        return -1;
    long long decimal = ft_atoll(input_address);
    if (decimal > UINT_MAX)
        return -1;
    return decimal;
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
        long long decimal = check_limits(input_address);
        if (decimal < 0) {
            fprintf(stderr, "ft_malcolm: decimal notation of IP must be unsigned int\n");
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

int check_format(char *input_address, size_t len) {
    int num = 0;
    int alpha = 0;
    int dot = 0;
    int dash = 0;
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
            dash = 1;
        else
            return -1;
    }
    if ((num && alpha && dot && dash) || // l0mk-e.com
       (!num && alpha && dot && dash) || // lomk-e.com
        (num && alpha && dot && !dash) || // l0mke.com
        (!num && alpha && !dot && !dash) || // localhost
        (!num && alpha && dot && !dash)) { // lomke.com
        return 2;
    }
    else if (num && dot && !alpha && !dash)
        return 0;
    else if (num && !dot && !alpha && !dash)
        return 1;
    else
        return -1;
}

int check_flag(char *arg, cli_flags_t *cli_flags) {
    if (ft_strncmp(arg, "--help", sizeof("--help")) == 0 ||\
        ft_strncmp(arg, "-h", sizeof("-h")) == 0) {
        cli_flags->help = 1;
        return 15;
    }
    else if (ft_strncmp(arg, "--force", sizeof("--force")) == 0 ||\
             ft_strncmp(arg, "-f", sizeof("-f")) == 0) {
        if (cli_flags->force) {
            fprintf(stderr, "ft_malcolm: duplicate flag detected\n");
            return 0;
        }
        cli_flags->force = 1;
        return 15;
    }
    else if (ft_strncmp(arg, "--verbose", sizeof("--verbose")) == 0 ||\
             ft_strncmp(arg, "-v", sizeof("-v")) == 0) {
        if (cli_flags->verbose) {
            fprintf(stderr, "ft_malcolm: duplicate flag detected\n");
            return 0;
        }
        cli_flags->verbose = 1;
        return 15;
    }
    else if (ft_strncmp(arg, "-vf", sizeof("-vf")) == 0 ||\
             ft_strncmp(arg, "-fv", sizeof("-fv")) == 0) {
        if (cli_flags->force || cli_flags->verbose) {
            fprintf(stderr, "ft_malcolm: duplicate flag detected\n");
            return 0;
        }
        cli_flags->verbose = 1;
        cli_flags->force = 1;
        return 15;
    }
    else {
        fprintf(stderr, "ft_malcolm: invalid flag provided (%s), please use --help (-h)\n", arg);
        return 0;
    }
    return 0;
}

int take_input(char *arg, raw_input_t *raw_input, int order, int IP_format) {
    char *convertedIP;
    if (order == 0) {
        convertedIP = convertIP(arg, IP_format);
        if (convertedIP) {
            raw_input->source_IP = convertedIP;
            raw_input->source_IP_format = IP_format;
        }
        else
            return 0;
    }
    else if (order == 1)
        raw_input->source_MAC = arg;
    else if (order == 2) {
        convertedIP = convertIP(arg, IP_format);
        if (convertedIP) {
            raw_input->target_IP = arg;
            raw_input->target_IP_format = IP_format;
        }
        else
            return 0;
    }
    else if (order == 3)
        raw_input->target_MAC = arg;
    return 1;
}


int check_input(char *arg, raw_input_t *raw_input, int order) {
    if (arg[0] == '-')
        return check_flag(arg, raw_input->flags);
    int ret = 0;
    if (order == 0 || order == 2) {
        int ip_format = check_format(arg, ft_strlen(arg));
        if (ip_format < 0) {
            fprintf(stderr, "ft_malcolm: invalid fromat of IP address (%s)\n", arg);
            return 0;
        }
        ret = parse_IP(arg, ip_format);
        if (ret)
            return take_input(arg, raw_input, order, ip_format);
        return ret;
    }
    if (order == 1 || order == 3) {
        ret = parse_MAC(arg);
        if (ret)
            return take_input(arg, raw_input, order, 0);
        return ret;
    }
    return 0;
}

int check_args(char **argv, int argc, raw_input_t *raw_input) {
    if (argc == 2 && ((ft_strncmp(argv[1], "--help", sizeof(argv[1])) == 0) ||\
                     (ft_strncmp(argv[1], "-h", sizeof(argv[1])) == 0))) {
                        raw_input->flags->help = 1;
                        return 0;
    }
    int order = 0;
    int value = 0;
    for (int i = 1; i < argc; i++) {
        value = check_input(argv[i], raw_input, order);
        if (value == 0) {
            fprintf(stderr, "Try './ft_malcolm --help' for more information\n");
            return 1;
        }
        else if (value == 15 && (order == 0 || order == 4))
            continue;
        else if (value == 1 || value == 2)
            order += 1;
    }
    return 0;
}