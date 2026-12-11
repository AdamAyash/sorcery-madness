#include "PacketHeader.h"
#include "../Serialization/PacketReader.h"
#include "../Serialization/PacketWriter.h"

namespace networking
{
	bool PacketHeader::Serialize(IN PacketWriter& oWriter) const
	{
		oWriter.Write(nRequestId);
		oWriter.Write(static_cast<uint16_t>(eRetryPolicy));
		oWriter.Write(static_cast<uint16_t>(ePacketSendStrategy));
		oWriter.Write(static_cast<uint16_t>(ePacketType));

		return true;
	}
	bool PacketHeader::Deserialize(IN PacketReader& oReader)
	{
		if (!oReader.ReadInteger(nRequestId))
		{
			//TODO LOG
			return false;
		}

		uint16_t sRetryPolicy = 0;
		if (!oReader.ReadShort(sRetryPolicy))
		{
			//TODO LOG
			return false;
		}

		eRetryPolicy = static_cast<PacketRetryPolicy>(sRetryPolicy);

		uint16_t sPacketSendStrategy = 0;
		if (!oReader.ReadShort(sPacketSendStrategy))
		{
			//TODO LOG
			return false;
		}

		ePacketSendStrategy = static_cast<PacketSendStrategy>(sPacketSendStrategy);

		uint16_t sPacketType = 0;
		if (!oReader.ReadShort(sPacketType))
		{
			//TODO LOG
			return false;
		}

		ePacketType = static_cast<PacketTypes>(sPacketType);

		return true;
	}

	size_t PacketHeader::GetPacketSize() const
	{
		return sizeof(uint32_t) +
			sizeof(PacketRetryPolicy) +
			sizeof(PacketSendStrategy) +
			sizeof(PacketTypes);
	}
}