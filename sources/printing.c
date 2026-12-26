#include "../includes/main.h"

void print_help(void) {
    printf("Usage: ./ft_malcolm [flags] <source_ip> <source_mac> <target_ip> <target_mac> [flags]\n");
    printf("\n");
    printf("ft_malcolm performs a basic ARP spoofing attack: it waits for an ARP\n");
    printf("request from the target asking about the source IP, then replies with\n");
    printf("the given spoofed MAC address.\n");
    printf("\n");
    printf("Arguments:\n");
    printf("  source_ip     IPv4 address to spoof (dotted, decimal, or hostname)\n");
    printf("  source_mac    MAC address to associate with source_ip\n");
    printf("  target_ip     IPv4 address of the target\n");
    printf("  target_mac    MAC address of the target\n");
    printf("\n");
    printf("Flags:\n");
    printf("  --force       keep sending spoofed ARP replies every second,\n");
    printf("                instead of exiting after a single reply\n");
    printf("  --verbose     print detailed packet information for the\n");
    printf("                received request and the sent reply\n");
    printf("  --help        show this help message and exit\n");
}