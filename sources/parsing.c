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

int parse_IP(char *input_address) {
    if (input_address == NULL)
        return 0;
    size_t len = ft_strlen(input_address);
    int IP_format = 1;
    for (size_t i = 0; i < len; i++) {
        if (input_address[i] == '.')
            IP_format = 0;
    }
    char *IP;
    if (IP_format == 1)
        IP = decToIP(ft_atoi(input_address));
    else
        IP = input_address;
    len = ft_strlen(IP);
    if (len > 15 || len < 7) {
        fprintf(stderr, "ft_malcolm: unknown host or invalid IP address: (%s)\n", IP);
        if (IP_format == 1)
            free(IP);
        return 0;
    }
    if (!ft_isdigit(IP[0])) {
        fprintf(stderr, "ft_malcolm: unknown host or invalid IP address: (%s)\n", IP);
        if (IP_format == 1)
            free(IP);
        return 0;
    }
    char octet[16] = "";
    int digit_count = 0, octet_count = 0;
    for (size_t i = 0; i < len; i++) {
        if (digit_count < 4 && (ft_isdigit(IP[i]) || IP[i] == '.') && octet_count < 4) {
            if (IP[i] != '.') {
                digit_count++;
                ft_strcat(octet, IP[i]);
            }
            if (IP[i] == '.') {
                if (octet[0] == '\0' || ft_atoi(octet) < 0 || ft_atoi(octet) > 255 || (ft_strlen(octet) > 1 && octet[0] == '0')) {
                    fprintf(stderr, "ft_malcolm: unknown host or invalid IP address: (%s)\n", IP);
                    if (IP_format == 1)
                        free(IP);
                    return 0;
                }
                octet_count++;
                ft_bzero(octet, sizeof(octet));
                digit_count = 0;
            }
        }
        else {
            fprintf(stderr, "ft_malcolm: unknown host or invalid IP address: (%s)\n", IP);
            if (IP_format == 1)
                free(IP);
            return 0;
        }
    }
    if (octet_count != 3 || octet[0] == '\0' || digit_count > 3 || ft_atoi(octet) < 0 || ft_atoi(octet) > 255 || (ft_strlen(octet) > 1 && octet[0] == '0')) {
        fprintf(stderr, "ft_malcolm: unknown host or invalid IP address: (%s)\n", IP);
        if (IP_format == 1)
            free(IP);
        return 0;
    }
    return 1;
};


// sest polja, u svakom polju moze biti hexadecimalni broj znaci ABCDEF i 0-9, svako polje razdvojeno sa :
// verovatno cu slican sistem kao i za IP adresu da idem kroz string i cuvam polja
// xx:xx:xx:xx:xx:xx 0 <= x <= 9 or x = "ABCDEF"
int check_for_hex(char c) {
    char *hex_chars = "ABCDEFabcdef";
    for (size_t i = 0; i < ft_strlen(hex_chars); i++)
        if (c == hex_chars[i])
            return 1;
    return 0;
}


int parse_MAC(char *MAC) {
    if (MAC == NULL)
        return 0;
    size_t len = ft_strlen(MAC);
    if (len != 17) {
        fprintf(stderr, "ft_malcolm: invalid mac address: (%s)\n", MAC);
        return 0;
    }
    if (!ft_isdigit(MAC[0]) && !check_for_hex(MAC[0])) {
        fprintf(stderr, "ft_malcolm: invalid mac address: (%s)\n", MAC);
        return 0;
    }
    int char_count = 0, field_count = 0;
    for (size_t i = 0; i < len; i++) {
        if (char_count < 3 && (ft_isdigit(MAC[i]) || check_for_hex(MAC[i]) || MAC[i] == ':') && field_count < 6) {
            if (MAC[i] != ':')
                char_count++;
            if (MAC[i] == ':') {
                if (char_count != 2) {
                    fprintf(stderr, "ft_malcolm: invalid mac address: (%s)\n", MAC);
                    return 0;
                }
                char_count = 0;
                field_count++;
            }
        }
        else {
            fprintf(stderr, "ft_malcolm: invalid mac address: (%s)\n", MAC);
            return 0;
        }
    }
    return 1;
};