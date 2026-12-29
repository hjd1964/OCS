// Alpaca IPv4 discovery responder.
#include "../Common.h"

#if ASCOM_ALPACA_SERVER == ON
#include "Alpaca.h"

#if OPERATIONAL_MODE == WIFI
  #include <WiFiUdp.h>
  static WiFiUDP discoveryUdp;
#elif OPERATIONAL_MODE == ETHERNET_TEENSY41
  #include <NativeEthernetUdp.h>
  static EthernetUDP discoveryUdp;
#elif OPERATIONAL_MODE >= ETHERNET_FIRST && OPERATIONAL_MODE <= ETHERNET_LAST
  #include <EthernetUdp.h>
  static EthernetUDP discoveryUdp;
#else
  #error "ASCOM Alpaca requires Wi-Fi or Ethernet"
#endif

static bool discoveryListening = false;
static unsigned long lastDiscoveryAttempt = 0;

void alpacaDiscoveryBegin() {
  discoveryUdp.stop();
  lastDiscoveryAttempt = millis();
  discoveryListening = discoveryUdp.begin(ALPACA_DISCOVERY_PORT) != 0;
  if (!discoveryListening) DLF("WRN: Alpaca discovery, UDP listener failed");
}

void alpacaDiscoveryPoll() {
  if (!discoveryListening) {
    if ((unsigned long)(millis() - lastDiscoveryAttempt) >= 5000UL) alpacaDiscoveryBegin();
    return;
  }

  int packetSize = discoveryUdp.parsePacket();
  if (packetSize <= 0) return;
  IPAddress remote = discoveryUdp.remoteIP();
  uint16_t remotePort = discoveryUdp.remotePort();
  char packet[16];
  int bytesRead = discoveryUdp.read((uint8_t *)packet, sizeof(packet));
  // Version 1 requests have exactly 16 bytes; reject oversized and partial packets.
  if (packetSize != (int)sizeof(packet) || bytesRead != (int)sizeof(packet) ||
      memcmp(packet, "alpacadiscovery1", sizeof(packet)) != 0) return;

  if (discoveryUdp.beginPacket(remote, remotePort)) {
    discoveryUdp.print("{\"AlpacaPort\":");
    discoveryUdp.print(ALPACA_PORT);
    discoveryUdp.print('}');
    discoveryUdp.endPacket();
  }
}
#endif
