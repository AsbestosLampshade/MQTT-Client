#line 1 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/.arduino-cli/data/packages/esp8266/hardware/esp8266/3.1.2/tools/sdk/lwip2/builder/glue-lwip/lwip-git.h"

#ifndef LWIP_GIT_H
#define LWIP_GIT_H

#include "lwipopts.h"
#include "lwip/netif.h"
#include "user_interface.h"

#define netif_sta (&netif_git[STATION_IF])
#define netif_ap  (&netif_git[SOFTAP_IF])
extern struct netif netif_git[2];

#endif // LWIP_GIT_H
