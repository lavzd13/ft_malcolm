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

void print_mac(const char *label, unsigned char *mac) {
    printf("%s", label);
    for (int i = 0; i < 6; i++) {
        printf("%02x", mac[i]);
        if (i < 5)
            printf(":");
    }
    printf("\n");
}

void print_ip(const char *label, unsigned char *ip) {
    printf("%s", label);
    char spa[INET_ADDRSTRLEN + 1];
    inet_ntop(AF_INET, ip, spa, INET_ADDRSTRLEN);
    printf("%s\n", spa);
}

void print_packet_verbose(eth_head_t *eth, arp_packet_t *arp) {
    printf("---- Ethernet header ----\n");
    print_mac("Destination MAC : ", eth->destination_MAC);
    print_mac("Source MAC      : ", eth->source_MAC);
    printf("EtherType       : 0x%04x\n", ntohs(eth->type));

    printf("---- ARP packet ----\n");
    printf("Hardware type   : %u\n", ntohs(arp->htype));
    printf("Protocol type   : 0x%04x\n", ntohs(arp->ptype));
    printf("Hardware len    : %u\n", arp->halen);
    printf("Protocol len    : %u\n", arp->plen);
    printf("Operation       : %u (%s)\n", ntohs(arp->oper),
           ntohs(arp->oper) == 1 ? "request" : ntohs(arp->oper) == 2 ? "reply" : "unknown");

    print_mac("Sender MAC      : ", arp->sha);
    print_ip("Sender IP       : ", arp->spa);

    print_mac("Target MAC      : ", arp->tha);
    print_ip("Target IP       : ", arp->tpa);
    printf("\n");
}

void print_request(eth_head_t *eth_head, arp_packet_t *arp, cli_arg_t *cli_args) {
    printf("\nAn ARP request has been received...\n");
    if (cli_args->flags->verbose)
        print_packet_verbose(eth_head, arp);
    else {
        print_mac("MAC address of request: ", arp->sha);
        print_ip("IP address of request: ", arp->spa);
    }
}