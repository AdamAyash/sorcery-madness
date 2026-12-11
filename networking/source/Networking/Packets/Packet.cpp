#include "Packet.h"
#include "../Serialization/PacketWriter.h"
#include "../Serialization/PacketReader.h"

namespace networking
{
	bool Packet::Serialize(IN PacketWriter& oWriter) const
	{
		oWriter.Write(oPacketHeader);

		return true;
	}

	bool Packet::Deserialize(IN PacketReader& oReader)
	{
		if (!oReader.Read(oPacketHeader))
		{
			//TODO LOG
			return false;
		}

		return true;
	}

	size_t Packet::GetPacketSize() const
	{
		return oPacketHeader.GetPacketSize();
	}
}