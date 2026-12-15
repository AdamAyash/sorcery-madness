#pragma once

#include <Common/Common.h>
#include "PacketTypes.h"
#include "PacketRetryPolicy.h"
#include "PacketSendStrategy.h"
#include "../Version/ProtocolVersion.h"
#include <Common/Serialization/ISerializable.h>
#include "../NetworkingConfig.h"

namespace networking
{
	class PacketWriter;
	class PacketReader;

	class PacketHeader final : public common::ISerializable
	{
	public:
		PacketHeader() = default;
		~PacketHeader() = default;
		
	public:
		bool Serialize(IN common::PacketWriter& oWriter) const override;
		bool Deserialize(IN common::PacketReader& oReader) override;

		size_t GetSize() const override;

	public:
		uint32_t nRequestId = 0;
		uint32_t nProtocolMagic = n_PROTOCOL_MAGIC;
		uint16_t sProtocolVersion = ProtocolVersion::GetVersion();
		PacketTypes ePacketType = PacketTypes::Undefined;
		PacketRetryPolicy eRetryPolicy = PacketRetryPolicy::Limited;
		PacketSendStrategy ePacketSendStrategy = PacketSendStrategy::Unreliable;
	};
}
