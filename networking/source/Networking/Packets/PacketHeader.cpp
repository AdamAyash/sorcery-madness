#include "PacketHeader.h"
#include "../Serialization/PacketReader.h"
#include "../Serialization/PacketWriter.h"
#include "../LogMessages/NetworkingLogMessages.h"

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
			LOG_DEBUG(NET_LOG_PACKET_HEADER_FIELD_READ_FAILED, "RequestId");
			return false;
		}

		uint16_t sRetryPolicy = 0;
		if (!oReader.ReadShort(sRetryPolicy))
		{
			LOG_DEBUG(NET_LOG_PACKET_HEADER_FIELD_READ_FAILED, "RetryPolicy");
			return false;
		}

		eRetryPolicy = static_cast<PacketRetryPolicy>(sRetryPolicy);

		uint16_t sPacketSendStrategy = 0;
		if (!oReader.ReadShort(sPacketSendStrategy))
		{
			LOG_DEBUG(NET_LOG_PACKET_HEADER_FIELD_READ_FAILED, "SendStrategy");
			return false;
		}

		ePacketSendStrategy = static_cast<PacketSendStrategy>(sPacketSendStrategy);

		uint16_t sPacketType = 0;
		if (!oReader.ReadShort(sPacketType))
		{
			LOG_DEBUG(NET_LOG_PACKET_HEADER_FIELD_READ_FAILED, "Type");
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