#include "../includes/main.h"

volatile sig_atomic_t g_shutdown = 0;

int main(int argc, char **argv) {
    if (argc != 2 && (argc < 5 || argc > 7)) {
        fprintf(stderr, "Usage: ./ft_malcolm [flags] <source_ip> <source_mac> <target_ip> <target_mac> [flags]\n");
        return 1;
    }
    if (init_program(argv, argc))
        return 1;
    return 0;
}