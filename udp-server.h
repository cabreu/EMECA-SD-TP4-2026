#ifndef UDP_SERVER
#define UDP_SERVER

#include "contiki.h"
#include "simple-udp.h"
#include "net/ip/uip-debug.h"
#include "net/ip/uiplib.h"
#include "sensor-common.h"
#include <stdio.h>

static struct simple_udp_connection udp_conn;

PROCESS(udp_server_process, "UDP Server");
AUTOSTART_PROCESSES(&udp_server_process);

static void udp_rx_callback(struct simple_udp_connection *c, const uip_ipaddr_t *sender_addr,
                            uint16_t sender_port, const uip_ipaddr_t *receiver_addr,
                            uint16_t receiver_port, const uint8_t *data, uint16_t datalen);

#endif /* UDP_SERVER */