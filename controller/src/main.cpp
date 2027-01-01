#include <Arduino.h>
#include <gn10_can/core/can_bus.hpp>
#include "driver_esp32_can.hpp"
#include "PS4Controller.h"
#include "controller_information.hpp"
#include "controller_server.hpp"
#include <cstring>

// bus and driver
gn10_can::drivers::DriverESP32CAN can_driver;
gn10_can::CANBus can_bus{can_driver};

// devices
gn10_can::devices::ControllerServer<ControllerInfomation> controller(can_bus, 1);
ControllerInfomation controller_info;

// ps4 data
PS4Controller last_PS4;

// flag
bool hand_catch = false;

void setup()
{
  // serial start
  Serial.begin(115200);
  PS4.begin("c0:5d:89:88:78:dc");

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
  // controller.get_init(); の前あたり
  volatile uint32_t *can_ier = (volatile uint32_t *)0x3FF6B010;
  *can_ier &= ~0x10; // 速度を半分にするビットを解除

  controller.get_init();
  Serial.println("sucessed to initialize CAN driver!");
}

void assign_ps4_data()
{
  // hand for catch
  const bool torriger = PS4.Circle() && !last_PS4.Circle();

  if (torriger)
  {
    hand_catch != hand_catch;
  }

  // 送信関数を入れる
  controller_info.arm_catch = hand_catch;
  controller_info.arm_release = !hand_catch;

  // stick
  int8_t Lstick[2];
  Lstick[0] = PS4.LStickX();
  Lstick[1] = PS4.LStickY();
  int8_t Rstick[2];
  Rstick[0] = PS4.RStickX();
  Rstick[1] = PS4.RStickY();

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
    assign_ps4_data(); // 追加
    controller.send_operation_data(controller_info);
  }
  else
  {
    memset(&controller_info, 0, sizeof(controller_info));
    controller.send_operation_data(controller_info);
  }
  Serial.println("loop");
  delay(10); // 100Hz
}
