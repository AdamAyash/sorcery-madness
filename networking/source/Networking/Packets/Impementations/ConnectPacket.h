#pragma once

#include "../Packet.h"

namespace networking
{
	class ConnectPacket final : public Packet
	{
	public:
		ConnectPacket();
		~ConnectPacket() = default;
	};
}