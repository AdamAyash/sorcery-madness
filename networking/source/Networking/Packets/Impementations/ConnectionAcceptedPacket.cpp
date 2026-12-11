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

	bool ConnectionAcceptedPacket::Serialize(IN PacketWriter& oWriter) const
	{
		if (!BASE::Serialize(oWriter))
			return false;

		oWriter.Write(nSessionId);

		return true;
	}

	bool ConnectionAcceptedPacket::Deserialize(IN PacketReader& oReader)
	{
		if (!BASE::Deserialize(oReader))
			return false;

		if (!oReader.ReadInteger(nSessionId))
			return false;

		return true;
	}

	size_t ConnectionAcceptedPacket::GetPacketSize() const
	{
		return BASE::GetPacketSize() + sizeof(uint32_t);
	}
}