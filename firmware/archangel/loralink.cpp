#include "loralink.h"
#include <SPI.h>
#include <LoRa.h>

extern SPIClass sdSPI;    

#define LORA_CS   2
#define LORA_RST  15
#define LORA_DIO0 39
#define LORA_FREQ 868E6

static bool ready = false;

bool loraInit() {
  LoRa.setSPI(sdSPI);
  LoRa.setPins(LORA_CS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(LORA_FREQ)) return false;
  LoRa.setSpreadingFactor(7);   
  LoRa.setSignalBandwidth(125E3);
  ready = true;
  return true;
}

void loraSend(const char* line) {
  if (!ready) return;
  if (LoRa.beginPacket() == 0) return;
  LoRa.print(line);
  LoRa.endPacket(true);
}