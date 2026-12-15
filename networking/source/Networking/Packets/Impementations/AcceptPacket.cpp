#include "AcceptPacket.h"
#include "../../LogMessages/NetworkingLogMessages.h"

namespace networking
{
	AcceptPacket::AcceptPacket()
	{
		oPacketHeader.ePacketType = PacketTypes::Accept;
	}

	bool AcceptPacket::Serialize(IN common::PacketWriter& oWriter) const
	{
		if (!BASE::Serialize(oWriter))
		{
			LOG_ERROR(NET_LOG_PACKET_HEADER_WRITE_FAILED, GetPacketName(oPacketHeader.ePacketType));
			return false;
		}

		oWriter.WriteInteger(nAcceptedPacketRequestId);

		return true;
	}

	bool AcceptPacket::Deserialize(IN common::PacketReader& oReader)
	{
		if (!BASE::Deserialize(oReader))
		{
			LOG_DEBUG(NET_LOG_PACKET_HEADER_READ_FAILED);
			return false;
		}
		
		if (!oReader.ReadInteger(nAcceptedPacketRequestId))
		{
			//TODO LOG
			return false;
		}

		return true;
	}

	size_t AcceptPacket::GetSize() const
	{
		return BASE::GetSize() + sizeof(uint32_t);
	}
}