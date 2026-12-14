// drivers/esp32_can/driver_esp32_can.hpp
#pragma once
#include <CAN.h>
#include <cstdint>
#include "gn10_can/drivers/can_driver_interface.hpp"

namespace gn10_can
{
    namespace drivers
    {

        /**
         * @brief ESP32 Arduino 環境向け CAN ドライバ実装
         * @note Arduino の CAN ライブラリ (arduino-CAN) をラップします。
         */
        class DriverESP32CAN : public ICANDriver
        {
        public:
            /**
             * @brief RX/TX ピンを設定する
             * @param rx RXピン番号
             * @param tx TXピン番号
             */
            void set_pin(uint8_t rx, uint8_t tx);

            /**
             * @brief CAN ペリフェラルを起動する
             * @param baud_rate ボーレート (例: 1000E3 = 1Mbps)
             * @return true 起動成功
             * @return false 起動失敗
             */
            bool begin(long baud_rate);

            bool send(const CANFrame &frame) override;
            bool receive(CANFrame &out_frame) override;
        };

    } // namespace drivers
} // namespace gn10_can