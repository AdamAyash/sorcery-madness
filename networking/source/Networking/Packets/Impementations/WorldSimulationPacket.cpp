#include "WorldSimulationPacket.h"
#include "../../NetworkingConfig.h"

namespace networking
{
	WorldSimulationPacket::WorldSimulationPacket()
	{
		oPacketHeader.ePacketType = PacketTypes::WorldSimulation;
	}

	bool WorldSimulationPacket::Serialize(IN common::PacketWriter& oWriter) const
	{
		if (!BASE::Serialize(oWriter))
		{
			return false;
		}

		oWriter.WriteInteger(static_cast<uint32_t>(oPlayers.size()));

		for (const auto& oPlayer : oPlayers)
		{
			oWriter.WriteInteger(oPlayer.nSessionId);
			oWriter.WriteFloat(oPlayer.fPositionX);
			oWriter.WriteFloat(oPlayer.fPositionY);
		}

		return true;
	}
	bool WorldSimulationPacket::Deserialize(IN common::PacketReader& oReader)
	{
		if (!BASE::Deserialize(oReader))
		{
			return false;
		}

		uint32_t nPlayerCount = 0;

		if (!oReader.ReadInteger(nPlayerCount))
			return false;

		// Prevent unreasonable allocations.
		if (nPlayerCount > n_MAX_PLAYER_SESSIONS_SUPPORTED)
			return false;

		oPlayers.clear();
		oPlayers.reserve(nPlayerCount);

		for (uint32_t nIndex = 0; nIndex < nPlayerCount; ++nIndex)
		{
			gameShared::Player oPlayer;

			if (!oReader.ReadInteger(oPlayer.nSessionId) ||
				!oReader.ReadFloat(oPlayer.fPositionX) ||
				!oReader.ReadFloat(oPlayer.fPositionY))
			{
				return false;
			}

			oPlayers.push_back(oPlayer);
		}

		return true;
	}

	size_t WorldSimulationPacket::GetSize() const
	{
		gameShared::Player oPlayer;
		return BASE::GetSize() + oPlayers.size() * oPlayer.GetSize();
	}
}