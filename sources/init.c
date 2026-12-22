#include "../includes/main.h"

int init_IP(char *cli, struct in_addr *ip_struct) {
    int check = 0;
    check = inet_pton(AF_INET, cli, &ip_struct->s_addr);
    if (check <= 0) {
        fprintf(stderr, "ft_malcolm: inet_pton failed in init_IP() function\n");
        return -1;
    }
    return 1;
}

int init_MAC(char *cli, unsigned char *MAC) {
    char *base = "0123456789abcdef";
    char **arr = ft_split(cli, ':');
    if (arr == NULL) {
        fprintf(stderr, "ft_malcolm: ft_split failed in init_MAC() function\n");
        return -1;
    }
    for (int i = 0; arr[i] != NULL; i++) {
        for (int j = 0; arr[i][j] != '\0'; j++)
            arr[i][j] = ft_tolower(arr[i][j]);
        MAC[i] = ft_atoi_base(arr[i], base);
        free(arr[i]);
    }
    free(arr);
    return 1;
}

int initialize(char **argv, cli_arg_t *args) {
    if (init_IP(argv[1], &args->source_IP) != 1 ||
        init_IP(argv[3], &args->target_IP) != 1 ) {
        return -1;
        }
    if (init_MAC(argv[2], args->source_MAC) != 1 ||
        init_MAC(argv[4], args->target_MAC) != 1) {
        return -1;
        }
    return 1;
}