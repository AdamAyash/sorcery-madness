#pragma once

namespace networking
{
    enum class PacketSendStrategy : uint16_t
    {
        Unreliable,
        Reliable
    };
}