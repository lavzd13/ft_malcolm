#include "../includes/main.h"

int create_socket(interface_info_t *interface) {
    int raw_socket;
    int socket_bind;
    struct sockaddr_ll server_addr;

    raw_socket = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ARP));
    if (raw_socket < 0) {
        fprintf(stderr, "ft_malcolm: socket() failed\n");
        return -1;
    }

    ft_bzero(&server_addr, sizeof(struct sockaddr_ll));
    server_addr.sll_family = AF_PACKET;
    server_addr.sll_protocol = htons(ETH_P_ARP);
    server_addr.sll_ifindex = interface->index;

    socket_bind = bind(raw_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (socket_bind < 0) {
        fprintf(stderr, "ft_malcolm: bind() failed\n");
        close(raw_socket);
        return -1;
    }

    return raw_socket;
}

int start(interface_info_t *interface,cli_arg_t *cli_args, int socket_fd) {
    unsigned char buffer[100];
    eth_head_t *eth_head = (eth_head_t *)buffer;
    arp_packet_t *arp = (arp_packet_t *)(buffer + sizeof(eth_head_t));

    while (1) {
        ssize_t rec = recvfrom(socket_fd, buffer, sizeof(buffer), 0, NULL, NULL);
        if (g_shutdown == 1) {
            close(socket_fd);
            return 1;
        }
        if (rec <= 0) {
            if (rec == -1) {
                fprintf(stderr, "ft_malcolm: recvfrom() failed\n");
                close(socket_fd);
                return -1;
            }
            else
                continue;
        }
        if (ntohs(arp->oper) == 1) {
             if (!ft_memcmp(&arp->spa, &cli_args->target_IP.s_addr, sizeof(cli_args->target_IP.s_addr)) &&
                 !ft_memcmp(&arp->tpa, &cli_args->source_IP.s_addr, sizeof(cli_args->source_IP.s_addr))) {
                printf("An ARP request has been broadcast.\n");
                printf("mac address of request: ");
                for (int i = 0; i < 6; i++) {
                    printf("%02x", arp->sha[i]);
                    if (i < 5)
                        printf(":");
                }
                char spa[INET_ADDRSTRLEN + 1];
                if (inet_ntop(AF_INET, arp->spa, spa, INET_ADDRSTRLEN))
                    printf("\nIP address of request: %s\n", spa);
                else {
                    fprintf(stderr, "ft_malcolm: inet_ntop() failed\n");
                    close(socket_fd);
                    return -1;
                }
                break;
            }
        }
        else
            continue;
    }

    struct sockaddr_ll addr;
    ft_bzero(&addr, sizeof(addr));
    addr.sll_halen = 6;
    addr.sll_family = AF_PACKET;
    addr.sll_ifindex = interface->index;
    ft_memcpy(addr.sll_addr, cli_args->target_MAC, sizeof(cli_args->target_MAC));

    arp->oper = htons(2);
    ft_memcpy(arp->sha, cli_args->source_MAC, sizeof(cli_args->source_MAC));
    ft_memcpy(arp->tha, cli_args->target_MAC, sizeof(cli_args->target_MAC));
    ft_memcpy(arp->spa, &cli_args->source_IP.s_addr, sizeof(cli_args->source_IP.s_addr));
    ft_memcpy(arp->tpa, &cli_args->target_IP.s_addr, sizeof(cli_args->target_IP.s_addr));
    ft_memcpy(eth_head->destination_MAC, cli_args->target_MAC, sizeof(cli_args->target_MAC));
    ft_memcpy(eth_head->source_MAC, interface->MAC, sizeof(interface->MAC));
    eth_head->type = htons(ETH_P_ARP);

    ssize_t send = sendto(socket_fd, buffer, sizeof(eth_head_t) + sizeof(arp_packet_t), 0, (struct sockaddr *)&addr, sizeof(addr));
    if (send <= 0) {
        close(socket_fd);
        fprintf(stderr, "ft_malcolm: sendto() failed\n");
        return -1;
    }

    close(socket_fd);
    return 0;
}