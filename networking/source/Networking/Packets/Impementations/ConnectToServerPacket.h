#pragma once

#include "../Packet.h"

namespace networking
{
	class ConnectToServerPacket final : public Packet
	{
	public:
		ConnectToServerPacket();
		~ConnectToServerPacket() = default;
	};
}