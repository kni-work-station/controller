#include <Arduino.h>
#include <CAN.h>

void setup()
{
  Serial.begin(115200);
  CAN.setPins(25, 26); // RX, TX
  if (!CAN.begin(1000E3))
  {
    Serial.println("CAN begin failed");
    while (true)
      delay(1000);
  }
  *(volatile uint32_t *)0x3FF6B010 &= ~0x10; // 速度半減の対策
}

void loop()
{
  Serial.print("send... ");
  CAN.beginPacket(0x123);
  CAN.write(0x01);
  Serial.println(CAN.endPacket() ? "OK" : "NG");
  delay(100);
}