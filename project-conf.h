#ifndef PROJECT_CONF_H_
#define PROJECT_CONF_H_

// Define se o envio de pacotes é UNICAST ou MULTICAST. Se UNICAST=0 então o envio é MULTICAST
#define UNICAST 1

#undef UIP_CONF_ND6_DEF_MAXDADNS
#define UIP_CONF_ND6_DEF_MAXDADNS 0

/* 1. Desativar RPL (Comunicação de 1 salto) para poupar RAM e reduzir tráfego de controlo */
#undef UIP_CONF_IPV6_RPL
#define UIP_CONF_IPV6_RPL 0

/* 2. Camada RDC (Radio Duty Cycling) - nullrdc (sempre ligado) ou contikimac (poupança) */
#undef NETSTACK_CONF_RDC
#define NETSTACK_CONF_RDC nullrdc_driver 

/* 3. Taxa de verificação de canal do RDC (Quantas vezes acorda por segundo) */
#undef NETSTACK_CONF_RDC_CHANNEL_CHECK_RATE
#define NETSTACK_CONF_RDC_CHANNEL_CHECK_RATE 8

/* 4. Camada MAC - CSMA (Carrier Sense Multiple Access) para evitar colisões */
#undef NETSTACK_CONF_MAC
#define NETSTACK_CONF_MAC csma_driver

/* 5. Definição do Framer para rádio 802.15.4 */
#undef NETSTACK_CONF_FRAMER
#define NETSTACK_CONF_FRAMER framer_802154

/* 6. Ativar módulo de medição de energia */
#define ENERGEST_CONF_ON 1

#endif