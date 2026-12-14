#include "ConnectionAcceptedPacket.h"

namespace networking
{
	ConnectionAcceptedPacket::ConnectionAcceptedPacket()
	{
		oPacketHeader.ePacketType = PacketTypes::ConnectionAccepted;
		oPacketHeader.ePacketSendStrategy = PacketSendStrategy::Reliable;
	}

	ConnectionAcceptedPacket::~ConnectionAcceptedPacket()
	{
	}

	bool ConnectionAcceptedPacket::Serialize(IN common::PacketWriter& oWriter) const
	{
		if (!BASE::Serialize(oWriter))
			return false;

		oWriter.WriteInteger(nSessionId);

		return true;
	}

	bool ConnectionAcceptedPacket::Deserialize(IN common::PacketReader& oReader)
	{
		if (!BASE::Deserialize(oReader))
			return false;

		if (!oReader.ReadInteger(nSessionId))
			return false;

		return true;
	}

	size_t ConnectionAcceptedPacket::GetSize() const
	{
		return BASE::GetSize() + sizeof(uint32_t);
	}
}