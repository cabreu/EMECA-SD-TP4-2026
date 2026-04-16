CFLAGS += -DPROJECT_CONF_H=\"project-conf.h\"

CONTIKI_PROJECT = udp-server udp-client
all: $(CONTIKI_PROJECT)

# Incluir os ficheiros .c dos sensores modulares
PROJECT_SOURCEFILES += sensor-temp.c sensor-button.c

CONTIKI = ../contiki
include $(CONTIKI)/Makefile.include
