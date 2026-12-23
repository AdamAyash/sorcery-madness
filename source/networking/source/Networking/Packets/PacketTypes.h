#pragma once

namespace networking
{
	enum class PacketTypes : uint16_t
	{
		Undefined,
		Accept,
		Connect,
		Disconnect,
		ConnectionAccepted,
		WorldSimulation,
		MovePlayer,

		PacketCount
	};

	inline const std::string GetPacketName(const PacketTypes ePacketType)
	{
		switch (ePacketType)
		{
		case PacketTypes::Accept:
			return "Accept";
		case PacketTypes::Connect:
			return "Connect";
		case PacketTypes::Disconnect:
			return "Disconnect";
		case PacketTypes::ConnectionAccepted:
			return "ConnectionAccepted";
		case PacketTypes::WorldSimulation:
			return "ServerSimulation";
		case PacketTypes::MovePlayer:
			return "MovePlayer";

		default:
			return "Not implemented packet type.";
		}
	}
}
