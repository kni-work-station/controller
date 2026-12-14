// drivers/esp32_can/driver_esp32_can.cpp
#include "driver_esp32_can.hpp"

namespace gn10_can
{
    namespace drivers
    {

        void DriverESP32CAN::set_pin(uint8_t rx, uint8_t tx)
        {
            CAN.setPins(rx, tx);
        }

        bool DriverESP32CAN::begin(long baud_rate)
        {
            return CAN.begin(baud_rate);
        }

        bool DriverESP32CAN::send(const CANFrame &frame)
        {
            CAN.beginPacket(frame.id);
            CAN.write(frame.data.data(), frame.dlc);
            return CAN.endPacket();
        }

        bool DriverESP32CAN::receive(CANFrame &out_frame)
        {
            // parsePacket() は受信データがなければ 0 を返す（非ブロッキング）
            int packet_size = CAN.parsePacket();
            if (packet_size == 0)
            {
                return false;
            }

            out_frame.id = CAN.packetId();
            out_frame.dlc = static_cast<uint8_t>(packet_size);
            CAN.readBytes(out_frame.data.data(), packet_size);
            return true;
        }

    } // namespace drivers
} // namespace gn10_can