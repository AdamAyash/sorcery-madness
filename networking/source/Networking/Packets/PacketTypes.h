#pragma once

namespace networking
{
	enum class PacketTypes : uint16_t
	{
		Undefined,
		Accept,
		Connect,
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
		case PacketTypes::Connect:
			return "Connect";
		case PacketTypes::ConnectionAccepted:
			return "ConnectionAccepted";
		case PacketTypes::WorldSimulation:
			return "ServerSimulation";

		default:
			return "Not implemented packet type.";
		}
	}
}
