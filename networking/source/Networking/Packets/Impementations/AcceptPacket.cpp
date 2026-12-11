#include "AcceptPacket.h"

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
			//TODO LOG
			return false;
		}

		oWriter.Write(nAcceptedPacketRequestId);

		return true;
	}

	bool AcceptPacket::Deserialize(IN PacketReader& oReader)
	{
		if (!BASE::Deserialize(oReader))
		{
			//TODO LOG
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