#pragma once

namespace networking
{
	enum class PacketTypes : uint16_t
	{
		Undefined,
		Accept,
		ConnectToServer,
		ConnectionAccepted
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

		default:
			return "Not implemented packet type.";
		}
	}
}
