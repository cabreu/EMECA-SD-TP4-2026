#include "udp-client.h"

static struct simple_udp_connection udp_conn;
static uint16_t current_seq = 0;

PROCESS(udp_client_process, "UDP Client");
AUTOSTART_PROCESSES(&udp_client_process);

PROCESS_THREAD(udp_client_process, ev, data)
{
	static struct etimer delay_timer;
	static uip_ipaddr_t dest_ipaddr;
	static uip_lladdr_t dest_mac; // Variável para guardar o MAC do Servidor no SKY

	PROCESS_BEGIN();

	printf("A iniciar Cliente UDP...\n");
	//simple_udp_register(&udp_conn, UDP_PORT, NULL, UDP_PORT, NULL);
	if(simple_udp_register(&udp_conn, UDP_PORT, NULL, UDP_PORT, NULL) == 0)
	{
		printf("[ERRO FATAL] Não foi possível registar a ligação UDP!\n");
	} else
	{
		printf("[OK] Ligação UDP registada com sucesso.\n");
	}

	// Esperar 30 segundos antes de fazer qualquer coisa!
    printf("[CLIENT] A aguardar que a rede estabilize...\n");
    etimer_set(&delay_timer, CLOCK_SECOND * 30);
    PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&delay_timer));

	#if UNICAST
		#if CONTIKI_TARGET_SKY
			// Configurar o IP do Servidor manualmente (fe80:0000:0000:0000:0212:7401:0001:0101)
			
			uip_ip6addr(&dest_ipaddr, 0xfe80, 0x0000, 0x0000, 0x0000, 0x0212, 0x7401, 0x0001, 0x0101);
			// Configurar o MAC do Servidor manualmente (00:12:74:01:00:01:01:01)
			dest_mac.addr[0] = 0x00;
			dest_mac.addr[1] = 0x12;
			dest_mac.addr[2] = 0x74;
			dest_mac.addr[3] = 0x01;
			dest_mac.addr[4] = 0x00;
			dest_mac.addr[5] = 0x01;
			dest_mac.addr[6] = 0x01;
			dest_mac.addr[7] = 0x01;

			// Forçar a entrada na tabela de vizinhos do IPv6! (Bypass ao ICMPv6 NS)
			uip_ds6_nbr_add(&dest_ipaddr, &dest_mac, 0, NBR_REACHABLE, NBR_TABLE_REASON_IPV6_ND, NULL);
		#elif CONTIKI_TARGET_Z1
			// Configurar o IP do Servidor manualmente (fe80:0000:0000:0000:c30c:0000:0000:0001)
			uip_ip6addr(&dest_ipaddr, 0xfe80, 0x0000, 0x0000, 0x0000, 0xc30c, 0x000, 0x0000, 0x0001);
			
			// Configurar o MAC do Servidor manualmente (c1:0c:00:00:00:00:00:01)
			dest_mac.addr[0] = 0xc1;
			dest_mac.addr[1] = 0x0c;
			dest_mac.addr[2] = 0x00;
			dest_mac.addr[3] = 0x00;
			dest_mac.addr[4] = 0x00;
			dest_mac.addr[5] = 0x00;
			dest_mac.addr[6] = 0x00;
			dest_mac.addr[7] = 0x01;

			// Forçar a entrada na tabela de vizinhos do IPv6! (Bypass ao ICMPv6 NS)
			uip_ds6_nbr_add(&dest_ipaddr, &dest_mac, 0, NBR_REACHABLE, NBR_TABLE_REASON_IPV6_ND, NULL);
		#endif
	#else
		uip_create_linklocal_allnodes_mcast(&dest_ipaddr);
	#endif

    printf("[CLIENT] Rede estabilizada. A iniciar sensores...\n");
	#if CONTIKI_TARGET_SKY
		printf("[CLIENT] A iniciar processo de sensor de temperatura...\n");
		temp_start();
	#elif CONTIKI_TARGET_Z1
		printf("[CLIENT] A iniciar processo modular de sensor de botão...\n");
		button_start();
		temp_start();
	#endif

	while(1)
	{
		PROCESS_WAIT_EVENT();

		#if CONTIKI_TARGET_SKY
			if(ev == event_temp_reading)
		#elif CONTIKI_TARGET_Z1
			if((ev == event_button_pressed) || (ev == event_temp_reading))
		#endif
		{
			pacote_sensor_t *p_in = (pacote_sensor_t *)data;

			// Copiar os dados do sensor para um pacote local
			pacote_sensor_t pacote;
    		pacote.id = p_in->id;
    		pacote.value = p_in->value;
    		pacote.timestamp = p_in->timestamp;
			pacote.seq = ++current_seq;

			simple_udp_sendto(&udp_conn, &pacote, sizeof(pacote_sensor_t), &dest_ipaddr);
			printf("[CLIENT] PACKET POST Seq=%d\n", pacote.seq);

			/*
			int i;
			printf("[DEBUG] Dados enviados para: ");
			for(i = 0; i < 16; i++)
			{
				printf("%02x", dest_ipaddr.u8[i]);
				if(i % 2 == 1 && i < 15) printf(":");
			}
			printf("\n");
			*/

			energest_flush();
			printf("[ENERGEST] CPU: %lu | LPM: %lu | Listen: %lu | Transmit: %lu\n", 
			energest_type_time(ENERGEST_TYPE_CPU),
			energest_type_time(ENERGEST_TYPE_LPM),
			energest_type_time(ENERGEST_TYPE_LISTEN),
			energest_type_time(ENERGEST_TYPE_TRANSMIT));
		}
	}

	PROCESS_END();
}
