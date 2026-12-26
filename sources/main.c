#include "../includes/main.h"

volatile sig_atomic_t g_shutdown = 0;

int main(int argc, char **argv) {
    if (argc != 2 && (argc < 5 || argc > 7)) {
        fprintf(stderr, "Usage: ./ft_malcolm [flags] <source_ip> <source_mac> <target_ip> <target_mac> [flags]\n");
        return 1;
    }
    cli_flags_t cli_flags;
    ft_bzero(&cli_flags, sizeof(cli_flags_t));
    if (check_args(argv, argc, &cli_flags))
        return -1;

    if (cli_flags.help == 1) {
        print_help();
        return 0;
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
    if (status < 0) {
        close(socket_fd);
        return -1;
    }
    return 0;
};