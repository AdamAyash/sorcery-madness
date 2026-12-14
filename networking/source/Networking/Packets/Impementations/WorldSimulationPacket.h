#pragma once

#include "../Packet.h"
#include <vector>
#include <GameShared/Player.h>

namespace networking
{
	class WorldSimulationPacket : public Packet
	{
	public:
		WorldSimulationPacket();
		~WorldSimulationPacket() = default;

	public:
		 bool Serialize(IN common::PacketWriter& oWriter) const override;
		 bool Deserialize(IN common::PacketReader& oReader) override;
		 size_t GetSize() const override;

	public:
		std::vector<gameShared::Player> oPlayers;
	};
}