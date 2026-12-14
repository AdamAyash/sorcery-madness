#pragma once

namespace networking
{
	enum class PacketTypes : uint16_t
	{
		Undefined,
		Accept,
		ConnectToServer,
		ConnectionAccepted,
		WorldSimulation,

		PacketCount
	};

	inline const std::string GetPacketName(const PacketTypes ePacketType)
	{
		switch (ePacketType)
		{
		case PacketTypes::Accept:
			return "Accept";
		case PacketTypes::ConnectToServer:
			return "ConnectToServer";
		case PacketTypes::ConnectionAccepted:
			return "ConnectionAccepted";
		case PacketTypes::WorldSimulation:
			return "ServerSimulation";

		default:
			return "Not implemented packet type.";
		}
	}
}
