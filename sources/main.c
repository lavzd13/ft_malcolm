#include "../includes/main.h"

volatile sig_atomic_t g_shutdown = 0;

int main(int argc, char **argv) {
    if (argc != 5) {
        printf("Proper usage: ./ft_malcolm <source_IP> <source_MAC> <target_IP> <target_MAC>\n");
        return 1;
    };
    for (int i = 1; i < argc; i++) {
        if (i % 2 != 0) {
            if (!parse_IP(argv[i]))
                return 1;
        }
        else {
            if (!parse_MAC(argv[i]))
                return 1;
        }
    }

    struct sigaction sig;
    ft_bzero(&sig, sizeof(sig));
    sig.sa_handler = signalHandler;
    sigaction(SIGINT, &sig, NULL);

    interface_info_t interface;
    ft_bzero(&interface, sizeof(interface_info_t));
    if (!find_interface(&interface))
        return -1;

    cli_arg_t cli_args;
    ft_bzero(&cli_args, sizeof(cli_arg_t));
    if (initialize(argv, &cli_args) == -1)
        return -1;

    int socket_fd = create_socket(&interface);
    if (socket_fd <= 0)
        return -1;

    int status = start(&interface, &cli_args, socket_fd);
    if (status < 0)
        return -1;
    return 0;
};