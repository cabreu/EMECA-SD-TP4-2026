#include "udp-server.h"

static void udp_rx_callback(struct simple_udp_connection *c, const uip_ipaddr_t *sender_addr,
                            uint16_t sender_port, const uip_ipaddr_t *receiver_addr,
                            uint16_t receiver_port, const uint8_t *data, uint16_t datalen)
{
  if(datalen == sizeof(pacote_sensor_t))
  {
    pacote_sensor_t *p = (pacote_sensor_t *)data;
    
    printf("[SERVER] Rx de ");
    uip_debug_ipaddr_print(sender_addr);
    printf(" | Seq: %u | SENSOR ID: %d | ", p->seq, p->id);

    /* Diferenciação lógica por tipo de mote / sensor para uma formatação correta no terminal */
    if((p->id == ID_SKY_TEMP) || (p->id == ID_Z1_TEMP))
    {
      int value = p->value;
      
      /* Solução segura para impressões C com valores fracionários negativos */
      int is_negative = (value < 0);
      if(is_negative) value = -value;
      
      int val_int = p->value/10;
      int val_frac = p->value%10;
      
      printf("Temp: %s%d.%d C", is_negative ? "-" : "", val_int, val_frac);
      
    } else if(p->id == ID_Z1_BUTTON)
    {
      /* Dados de um botão são discretos. Imprime diretamente o estado (ex: 1 = pressionado) */
      printf("Button State: %d", p->value);
    } else
    {
      printf("Valor Desconhecido: %d", p->value);
    }

    printf(" | Segs: %lu\n", p->timestamp);

  } else
  {
    printf("[SERVER] Aviso: Pacote recebido com tamanho incorreto (%u bytes)\n", datalen);
  }
}

PROCESS_THREAD(udp_server_process, ev, data)
{
  PROCESS_BEGIN();
  
  printf("A iniciar Servidor UDP na porta %d...\n", UDP_PORT);
  simple_udp_register(&udp_conn, UDP_PORT, NULL, UDP_PORT, udp_rx_callback);
  
  while(1)
  { 
    PROCESS_WAIT_EVENT(); 
  }
  
  PROCESS_END();
}
