// esp用のcommunication_module 的な
#pragma once

#include "gn10_can/core/can_device.hpp"
#include "gn10_can/utils/can_converter.hpp"
#include "can_id_gn.hpp"

namespace gn10_can
{
    namespace devices
    {
        template <typename ControllerData>
        class ControllerServer : public CANDevice
        {
        public:
            ControllerServer(CANBus &bus, uint8_t dev_id) : CANDevice(bus, id::id::to_device_type(id::gn::DeviceType::Controller), dev_id)
            {
                static_assert(sizeof(ControllerData) <= 8, "ControllerData must be 8 bytes or less");
            }

            bool get_init()
            {
                if (init_received_)
                {
                    init_received_ = false;
                    return true;
                }
                return false;
            }

            void send_operation_data(const ControllerData &controller_data)
            {
                std::array<uint8_t, sizeof(ControllerData)> data{};
                converter::pack(data, 0, controller_data);
                send(id::MsgTypeController::Operation, data);
            }

            void on_receive(const CANFrame &frame)
            {
                auto id_fields = id::unpack(frame.id);
                if (id_fields.is_command(id::MsgTypeController::Init))
                {
                    init_received_ = true;
                }
            }

        private:
            bool init_received_{false};
        };

    }
}