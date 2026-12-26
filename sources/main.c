#include "../includes/main.h"

volatile sig_atomic_t g_shutdown = 0;

int main(int argc, char **argv) {
    if (argc != 2 && (argc < 5 || argc > 7)) {
        fprintf(stderr, "Usage: ./ft_malcolm [flags] <source_ip> <source_mac> <target_ip> <target_mac> [flags]\n");
        return 1;
    }
    raw_input_t raw_input;
    cli_flags_t cli_flags;
    ft_bzero(&cli_flags, sizeof(cli_flags_t));
    ft_bzero(&raw_input, sizeof(raw_input_t));
    raw_input.flags = &cli_flags;
    if (check_args(argv, argc, &raw_input))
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
    cli_args.flags = &cli_flags;
    cli_args.raw_input = &raw_input;
    if (initialize(&cli_args) == -1)
        return -1;

    int socket_fd = create_socket(&interface);
    if (socket_fd <= 0)
        return -1;

    server_info_t   server;
    ft_bzero(&server, sizeof(server_info_t));
    server.interface = &interface;
    server.cli_args = &cli_args;
    server.socket_fd = socket_fd;

    int status = start(&server);
    if (status < 0) {
        close(socket_fd);
        return -1;
    }
    return 0;
};