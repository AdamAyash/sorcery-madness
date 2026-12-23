#include "DisconnectPacket.h"

namespace networking
{
	DisconnectPacket::DisconnectPacket()
	{
		oPacketHeader.ePacketType = PacketTypes::Disconnect;
	}

	DisconnectPacket::~DisconnectPacket()
	{
	}

	bool DisconnectPacket::Serialize(IN common::PacketWriter& oWriter) const
	{
		if (!BASE::Serialize(oWriter))
			return false;

		return true;
	}

	bool DisconnectPacket::Deserialize(IN common::PacketReader& oReader)
	{
		if (!BASE::Deserialize(oReader))
			return false;

			return false;

		return true;
	}

	size_t DisconnectPacket::GetSize() const
	{
		return BASE::GetSize();
	}
}