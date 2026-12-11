#pragma once

#include "../Packet.h"
#include "../../Serialization/PacketReader.h"
#include "../../Serialization/PacketWriter.h"

namespace networking
{
	class AcceptPacket final : public Packet
	{
	public:
		AcceptPacket();
		~AcceptPacket() = default;

	public:
		bool Serialize(IN PacketWriter& oWriter) const override;
		bool Deserialize(IN PacketReader& oReader) override;

		size_t GetPacketSize() const override;

	public:
		uint32_t nAcceptedPacketRequestId = 0;
	};
}
