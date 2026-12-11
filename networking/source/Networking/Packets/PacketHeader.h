#pragma once

#include <Common/Common.h>
#include "PacketTypes.h"
#include "PacketRetryPolicy.h"
#include "PacketSendStrategy.h"
#include "../Serialization/ISerializable.h"

namespace networking
{
	class PacketWriter;
	class PacketReader;

	class PacketHeader final : public ISerializable
	{
	public:
		PacketHeader() = default;
		~PacketHeader() = default;
		
	public:
		bool Serialize(IN PacketWriter& oWriter) const override;
		bool Deserialize(IN PacketReader& oReader) override;

		size_t GetPacketSize() const override;

	public:
		uint32_t nRequestId = 0;
		PacketTypes ePacketType = PacketTypes::Undefined;
		PacketRetryPolicy eRetryPolicy = PacketRetryPolicy::Limited;
		PacketSendStrategy ePacketSendStrategy = PacketSendStrategy::Unreliable;
	};
}
