#pragma once

#include <cstdint>
#include <cstddef>
#include <type_traits>

#include "gn10_can/core/can_id.hpp"
#include "gn10_can/core/can_frame.hpp"

namespace gn10_can
{
    namespace id
    {
        namespace gn
        {
            /**
             * @brief 追加のデバイスの種類
             */
            enum class DeviceType : uint8_t
            {
                Controller = 10,
                Md4 = 11,
            };
        }

        enum class MsgTypeController : uint8_t
        {
            Init = 0,
            Operation = 1,
        };

        enum class MsgTypeMd4 : uint8_t
        {
            Init = 0,
            Target = 1,
            Gain = 2,
            Feedback = 3,
            HardwareStatus = 4,
        };

        /**
         * @brief プロジェクト固有のデバイス種別を共通ライブラリ型へ変換する
         */
        constexpr DeviceType to_device_type(gn::DeviceType type) noexcept
        {
            return static_cast<DeviceType>(static_cast<uint8_t>(type));
        }

        /**
         * @brief プロジェクト固有のデバイス種別を受け取ってCAN-IDを生成する
         */
        template <typename CmdEnum>
        uint32_t pack_gn(gn::DeviceType type, uint8_t dev_id, CmdEnum cmd)
        {
            static_assert(std::is_enum<CmdEnum>::value, "Command must be an Enum class");
            return pack(to_device_type(type), dev_id, cmd);
        }

        /**
         * @brief プロジェクト固有のデバイス種別を使ってCANフレームを生成する
         */
        template <typename CmdEnum>
        CANFrame make_gn(
            gn::DeviceType type,
            uint8_t dev_id,
            CmdEnum cmd,
            const uint8_t *payload = nullptr,
            std::size_t length = 0)
        {
            static_assert(std::is_enum<CmdEnum>::value, "Command must be an Enum class");
            return CANFrame::make(to_device_type(type), dev_id, cmd, payload, length);
        }
    }
}
