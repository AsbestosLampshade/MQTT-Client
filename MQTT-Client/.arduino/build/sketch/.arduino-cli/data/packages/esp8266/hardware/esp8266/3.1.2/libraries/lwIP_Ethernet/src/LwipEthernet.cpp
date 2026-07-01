#line 1 "/mnt/data/Projects/Arduino/MQTT-Client/MQTT-Client/.arduino-cli/data/packages/esp8266/hardware/esp8266/3.1.2/libraries/lwIP_Ethernet/src/LwipEthernet.cpp"

#include <LwipEthernet.h>
#include <SPI.h>

#ifndef ETHERNET_SPI_CLOCK_DIV
#define ETHERNET_SPI_CLOCK_DIV SPI_CLOCK_DIV4  // 4MHz (SPI.h)
#endif

void SPI4EthInit()
{
    SPI.begin();
    SPI.setClockDivider(ETHERNET_SPI_CLOCK_DIV);
    SPI.setBitOrder(MSBFIRST);
    SPI.setDataMode(SPI_MODE0);
}
