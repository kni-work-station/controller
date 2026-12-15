#include <Arduino.h>
#include <gn10_can/core/can_bus.hpp>
#include "driver_esp32_can.hpp"
#include "PS4Controller.h"
#include "controller_information.hpp"

gn10_can::drivers::DriverESP32CAN can_driver;
gn10_can::CANBus can_bus{can_driver};
ControllerInfomation controller_info;

// flag
bool on_catch = false;

void setup()
{
  // serial start
  Serial.begin(115200);
  PS4.begin("address");

  // wait for ps4 controller
  while (!PS4.isConnected())
  {
    Serial.println("Waiting for PS4 controller connection...");
    delay(500);
  }
  Serial.println("PS4 Controller connected.");

  // can connection start
  can_driver.set_pin(25, 26);
  if (!can_driver.begin(1000E3))
  {
    Serial.println("failed to initialize CAN driver!");
    while (true)
    {
      delay(1000);
    }
  }
  Serial.println("sucessed to initialize CAN driver!");
}

void assign_ps4_data()
{
  // stick
  int8_t Lstick[2];
  Lstick[0] = PS4.LStickX();
  Lstick[1] = PS4.LStickY();
  int8_t Rstick[2];
  Rstick[0] = PS4.RStickX();
  Rstick[1] = PS4.RStickY();

  // servo
  if (PS4.Triangle() && !on_catch)
  {
    controller_info.arm_catch = 1;
  }

  // stickの値代入
  controller_info.stick_left[0] = Lstick[0]; // x
  controller_info.stick_left[1] = Lstick[1]; // y
  controller_info.stick_right[0] = Rstick[0];
  controller_info.stick_right[1] = Rstick[1];
}

// send control data
void loop()
{
  // 受信フレームを各デバイスに配送
  can_bus.update();

  if (PS4.isConnected())
  {
  }
}
