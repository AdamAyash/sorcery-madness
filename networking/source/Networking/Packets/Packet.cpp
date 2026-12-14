#include "Packet.h"
#include "../LogMessages/NetworkingLogMessages.h"

namespace networking
{
	bool Packet::Serialize(IN common::PacketWriter& oWriter) const
	{
		oWriter.WriteObject(oPacketHeader);

		return true;
	}

	bool Packet::Deserialize(IN common::PacketReader& oReader)
	{
		if (!oReader.ReadObject(oPacketHeader))
		{
			LOG_DEBUG(NET_LOG_PACKET_HEADER_READ_FAILED);
			return false;
		}

		if (oPacketHeader.ePacketType == PacketTypes::Undefined
			|| oPacketHeader.ePacketType >= PacketTypes::PacketCount)
			return false;

		return true;
	}

	size_t Packet::GetSize() const
	{
		return oPacketHeader.GetSize();
	}
}