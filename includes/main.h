#ifndef MAIN_H
#define MAIN_H

#include <errno.h>
#include <stdio.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <signal.h>
#include <net/if.h>
#include <ifaddrs.h>
#include <sys/time.h>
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

typedef struct raw_input {
    char        *source_IP;
    int          source_IP_format;
    char        *source_MAC;
    char        *target_IP;
    int          target_IP_format;
    char        *target_MAC;
    cli_flags_t *flags;
} raw_input_t;

typedef struct cli_arg {
    struct in_addr source_IP;
    struct in_addr target_IP;
    unsigned char  source_MAC[6];
    unsigned char  target_MAC[6];
    cli_flags_t    *flags;
    raw_input_t    *raw_input;
} cli_arg_t;

typedef struct server_info {
    cli_arg_t        *cli_args;
    arp_packet_t     *arp;
    eth_head_t       *eth_head;
    interface_info_t *interface;
    int               socket_fd;
} server_info_t;


/*----------------------------------------------*/
/*|                 parsing.c                  |*/
/*----------------------------------------------*/
int                 parse_IP(char *IP, int IP_format);
int                 parse_MAC(char *MAC);

/*----------------------------------------------*/
/*|                interface.c                 |*/
/*----------------------------------------------*/
interface_info_t   *find_interface(interface_info_t *interface);

/*----------------------------------------------*/
/*|                 server.c                   |*/
/*----------------------------------------------*/
int                 create_socket(interface_info_t *interface);
int                 start(server_info_t *server);

/*----------------------------------------------*/
/*|                  init.c                    |*/
/*----------------------------------------------*/
int                 initialize(cli_arg_t *args);
int                 init_program(char **argv, int argc);

/*----------------------------------------------*/
/*|                 signal.c                   |*/
/*----------------------------------------------*/
void                signalHandler(int sig);

/*----------------------------------------------*/
/*|              bonus_parsing.c               |*/
/*----------------------------------------------*/
int                 check_args(char **argv, int argc, raw_input_t *raw_input);
char               *convertIP(char *input_address, int IP_format);
int                 check_format(char *input_address, size_t len);
void                freeIP(char *IP, int format);

/*----------------------------------------------*/
/*|                printing.c                  |*/
/*----------------------------------------------*/
void                print_help(void);
void                print_mac(const char *label, unsigned char *mac);
void                print_packet_verbose(eth_head_t *eth, arp_packet_t *arp);
void                print_ip(const char *label, unsigned char *ip);
void                print_request(eth_head_t *eth_head, arp_packet_t *arp, cli_arg_t *cli_args);

#endif