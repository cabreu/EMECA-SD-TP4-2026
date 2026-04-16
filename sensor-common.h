#ifndef SENSOR_COMMON_H
#define SENSOR_COMMON_H

#define ID_Z1_TEMP    1
#define ID_SKY_TEMP   2
#define ID_Z1_BUTTON  3
#define ID_SKY_BUTTON 4
#define UDP_PORT      1234

/* O atributo packed previne bugs de alinhamento de memória entre arquiteturas heterogéneas */
typedef struct
{
  uint16_t seq;
  uint8_t id;
  uint32_t timestamp;
  int16_t value;
} __attribute__((packed)) pacote_sensor_t;

extern process_event_t event_temp_reading;
extern process_event_t event_button_pressed;

#endif