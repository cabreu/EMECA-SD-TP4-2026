
#include "sensor-button.h"

/*---------------------------------------------------------------------------*/

process_event_t event_button_pressed;
static pacote_sensor_t pacote_button;
static uint8_t id;

/*---------------------------------------------------------------------------*/

void button_start(void)
{
	if (process_is_running(&sensor_button_process)) return;
	process_start(&sensor_button_process, NULL);
    printf("[SENSORS] Button Process Activated ...\n");
}

void button_stop(void)
{
	if (!process_is_running(&sensor_button_process)) return;
	process_exit(&sensor_button_process);
    printf("[SENSORS] Button Process Stoped ...\n");
}

/*---------------------------------------------------------------------------*/

PROCESS(sensor_button_process, "Button Sensor");
#if AUTOSTART_BUTTON
    AUTOSTART_PROCESSES(&sensor_button_process);
#endif

/*---------------------------------------------------------------------------*/

PROCESS_THREAD(sensor_button_process, ev, data)
{    
    static int16_t cnt=0;

	PROCESS_BEGIN();
    printf("[SENSORS] Button Process Begin ...\n");

     /* Alocação do evento único deste módulo */
  	event_button_pressed = process_alloc_event();

    SENSORS_ACTIVATE(button_sensor);
    printf("[SENSORS] Button Sensor Activated ...\n");

	while(TRUE)
	{
        PROCESS_YIELD_UNTIL(ev == sensors_event && data == &button_sensor);

        #if CONTIKI_TARGET_Z1
            id=ID_Z1_BUTTON;
        #elif CONTIKI_TARGET_SKY
            id=ID_SKY_BUTTON;
        #endif

        /* Preencher a estrutura com os metadados e o valor lido */
        pacote_button.seq = ++cnt;
        pacote_button.id = id;
        pacote_button.timestamp = (uint32_t)clock_seconds();
        pacote_button.value = button_sensor.value(0);

        /* Enviar o ponteiro da estrutura para o processo principal via broadcast */
        process_post(PROCESS_BROADCAST, event_button_pressed, &pacote_button);
        printf("[SENSORS] BUTTON EVENT POST Seq=%d\n", pacote_button.seq);
  }

  PROCESS_END();
}

/*---------------------------------------------------------------------------*/
