#include "PacketHeader.h"
#include "../LogMessages/NetworkingLogMessages.h"

namespace networking
{
	bool PacketHeader::Serialize(IN common::PacketWriter& oWriter) const
	{
		oWriter.WriteInteger(nRequestId);
		oWriter.WriteInteger(nProtocolMagic);
		oWriter.WriteShort(sProtocolVersion);
		oWriter.WriteShort(static_cast<uint16_t>(eRetryPolicy));
		oWriter.WriteShort(static_cast<uint16_t>(ePacketSendStrategy));
		oWriter.WriteShort(static_cast<uint16_t>(ePacketType));

		return true;
	}
	bool PacketHeader::Deserialize(IN common::PacketReader& oReader)
	{
		if (!oReader.ReadInteger(nRequestId))
		{
			LOG_DEBUG(NET_LOG_PACKET_HEADER_FIELD_READ_FAILED, "RequestId");
			return false;
		}

		if (!oReader.ReadInteger(nProtocolMagic))
		{
			LOG_DEBUG(NET_LOG_PACKET_HEADER_FIELD_READ_FAILED, "ProtocolMagic");
			return false;
		}

		if (nProtocolMagic != n_PROTOCOL_MAGIC)
		{
			LOG_DEBUG(NET_LOG_PACKET_BAD_MAGIC, nProtocolMagic);
			return false;
		}

		if (!oReader.ReadShort(sProtocolVersion))
		{
			LOG_DEBUG(NET_LOG_PACKET_HEADER_FIELD_READ_FAILED, "ProtocolVersion");
			return false;
		}

		if (sProtocolVersion != s_PROTOCOL_VERSION)
		{
			LOG_WARN(NET_LOG_PROTOCOL_VERSION_MISMATCH, s_PROTOCOL_VERSION, sProtocolVersion);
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

	size_t PacketHeader::GetSize() const
	{
		return sizeof(uint32_t) +
			sizeof(uint32_t) +
			sizeof(uint16_t) +
			sizeof(PacketRetryPolicy) +
			sizeof(PacketSendStrategy) +
			sizeof(PacketTypes);
	}
}