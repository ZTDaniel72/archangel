#include <SPI.h>
#include <LoRa.h>

#define LORA_CS 5
#define LORA_RST 14
#define LORA_DIO0 27
#define LORA_FREQ 868E6

void setup() {
  Serial.begin(115200);
  LoRa.setPins(LORA_CS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("ground LoRa FAILED");
    while (1) delay(100);
  }
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(125E3);
  Serial.println("GROUND BRIDGE READY");
}

void loop() {
  if (LoRa.parsePacket() == 0) return;
  String pkt = "";
  while (LoRa.available()) pkt += (char)LoRa.read();
  Serial.println(pkt);
}
