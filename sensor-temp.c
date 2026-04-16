
#include "sensor-temp.h"

/*---------------------------------------------------------------------------*/

process_event_t event_temp_reading;
static pacote_sensor_t pacote_temp;
static struct etimer et;
static int16_t temp=0;
static int8_t id;

/*---------------------------------------------------------------------------*/

void temp_start(void)
{
	if (process_is_running(&sensor_temp_process)) return;
	process_start(&sensor_temp_process, NULL);
}

void temp_stop(void)
{
	if (!process_is_running(&sensor_temp_process)) return;
	process_exit(&sensor_temp_process);
}

int16_t temp_get(void)
{
	return temp;
}

/*---------------------------------------------------------------------------*/

PROCESS(sensor_temp_process, "Temperature Sensor");
#if AUTOSTART_TEMP
    AUTOSTART_PROCESSES(&sensor_temp_process);
#endif

/*---------------------------------------------------------------------------*/

PROCESS_THREAD(sensor_temp_process, ev, data)
{
	static int16_t cnt=0;

	PROCESS_BEGIN();
	printf("[SENSORS] Temperature Process Begin ...\n");

	/* Alocação do evento único deste módulo */
  	event_temp_reading = process_alloc_event();

	#if CONTIKI_TARGET_Z1
		SENSORS_ACTIVATE(tmp102);
	#elif CONTIKI_TARGET_SKY
		SENSORS_ACTIVATE(sht11_sensor);
	#endif
	printf("[SENSORS] Temperature Sensor Activated ...\n");

	etimer_set(&et, READING_TIME);

	while(TRUE)
	{
		PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&et));

		#if CONTIKI_TARGET_Z1
			//temp = tmp102.value(TMP102_READ);
			temp = (int16_t)(((int32_t)tmp102.value(TMP102_READ) * 10) / 128);
			id=ID_Z1_TEMP;
			//printf("Temperature: %d.%u C\n", temp/10, temp%10);
		#elif CONTIKI_TARGET_SKY
			temp = ((sht11_sensor.value(SHT11_SENSOR_TEMP) / 10) - 396);
			id=ID_SKY_TEMP;
			/*
			if (temp != lastTemp)
			{
				printf("Temperature: %d.%u C\n", temp/10, temp%10);
			}
			lastTemp = temp;
			*/
      	 #endif
		
		/* Preencher a estrutura com os metadados e o valor lido */
		pacote_temp.seq = ++cnt;
    	pacote_temp.id = id;
    	pacote_temp.timestamp = (uint32_t)clock_seconds();
    	pacote_temp.value = temp;
    
    	/* Enviar o ponteiro da estrutura para o processo principal via broadcast */
    	process_post(PROCESS_BROADCAST, event_temp_reading, &pacote_temp);
		printf("[SENSORS] TEMP EVENT POST Seq=%d\n", pacote_temp.seq);

	etimer_reset(&et);
  }

  PROCESS_END();
}

/*---------------------------------------------------------------------------*/
