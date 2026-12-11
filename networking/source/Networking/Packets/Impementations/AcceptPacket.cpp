#include "AcceptPacket.h"
#include "../../LogMessages/NetworkingLogMessages.h"

namespace networking
{
	AcceptPacket::AcceptPacket()
	{
		oPacketHeader.ePacketType = PacketTypes::Accept;
	}

	bool AcceptPacket::Serialize(IN PacketWriter& oWriter) const
	{
		if (!BASE::Serialize(oWriter))
		{
			LOG_ERROR(NET_LOG_PACKET_HEADER_WRITE_FAILED, GetPacketName(oPacketHeader.ePacketType));
			return false;
		}

		oWriter.Write(nAcceptedPacketRequestId);

		return true;
	}

	bool AcceptPacket::Deserialize(IN PacketReader& oReader)
	{
		if (!BASE::Deserialize(oReader))
		{
			LOG_DEBUG(NET_LOG_PACKET_HEADER_READ_FAILED);
			return false;
		}
		
		oReader.ReadInteger(nAcceptedPacketRequestId);

		return true;
	}

	size_t AcceptPacket::GetPacketSize() const
	{
		return BASE::GetPacketSize();
	}
}