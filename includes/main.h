#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <net/if.h>
#include <ifaddrs.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include "../libft/libft.h"
#include <linux/if_ether.h>
#include <netpacket/packet.h>


extern volatile sig_atomic_t g_shutdown;


typedef struct interface_info {
    int           index;
    unsigned char MAC[6];
} interface_info_t;

typedef struct eth_head {
    unsigned char  destination_MAC[6];
    unsigned char  source_MAC[6];
    unsigned short type;
} __attribute__((__packed__))
eth_head_t;

typedef struct arp_packet {
    unsigned short htype;
    unsigned short ptype;
    unsigned char  halen;
    unsigned char  plen;
    unsigned short oper;
    unsigned char  sha[6];
    unsigned char  spa[4];
    unsigned char  tha[6];
    unsigned char  tpa[4];
} __attribute__((__packed__))
arp_packet_t;

typedef struct cli_flags {
    int help;
    int verbose;
    int force;
} cli_flags_t;

typedef struct cli_arg {
    struct in_addr source_IP;
    struct in_addr target_IP;
    unsigned char  source_MAC[6];
    unsigned char  target_MAC[6];
    cli_flags_t    *flags;
} cli_arg_t;


int               parse_IP(char *IP);
int               parse_MAC(char *MAC);
int               create_socket(interface_info_t *interface);
interface_info_t *find_interface(interface_info_t *interface);
int               initialize(char **argv, cli_arg_t *args);
int               start(interface_info_t *interface, cli_arg_t *cli_args, int socket_fd);
void              signalHandler(int sig);
char             *convertIP(char *input_address, int IP_format);
int               check_format(char *input_address, size_t len);
void              freeIP(char *IP, int format);
int               check_args(char **argv, int argc, cli_flags_t *cli_flags);
void              print_help(void);

#endif