#include <Arduino.h>
#include <gn10_can/core/can_bus.hpp>
#include "driver_esp32_can.hpp"

gn10_can::drivers::DriverESP32CAN can_driver;
gn10_can::CANBus can_bus{can_driver};

/**
 * @brief PS4スティック入力にデッドゾーンを適用し、正規化された値を返す
 * @param raw    PS4スティックの生値 (-128 ~ 127)
 * @param deadzone_ratio デッドゾーンの比率 (0.0 ~ 1.0)
 * @return デッドゾーン適用済みの正規化値 (-1.0 ~ 1.0)
 */
static float apply_deadzone(int8_t raw, float deadzone_ratio)
{
  const float normalized = raw / 128.0f;
  if (fabsf(normalized) < deadzone_ratio)
  {
    return 0.0f;
  }
  return normalized;
}

void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  can_driver.set_pin(25, 26);
  if (!can_driver.begin(1000E3))
  {
    Serial.println("failed to initialize CAN driver!");
    while (true)
    {
      delay(1000);
    }
  }
}

void loop()
{
  // put your main code here, to run repeatedly:
  // 受信フレームを各デバイスに配送
  can_bus.update();
}
