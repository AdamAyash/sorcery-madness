#pragma once

#include <Common/Common.h>
#include "../NetworkingConfig.h"
#include <string>

namespace networking
{
    class ProtocolVersion : public common::NonCopyableObject
    {
        ProtocolVersion() = default;
        ~ProtocolVersion() = default;

    public:
        static uint16_t GetVersion()
        {
            return sVersion;
        }

    private:
        const static std::uint16_t sVersion = s_PROTOCOL_VERSION;
    };
}