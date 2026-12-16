#pragma once

#include "../Packet.h"

namespace networking
{
	class AcceptPacket final : public Packet
	{
	public:
		AcceptPacket();
		~AcceptPacket() = default;

	public:
		bool Serialize(IN common::PacketWriter& oWriter) const override;
		bool Deserialize(IN common::PacketReader& oReader) override;

		size_t GetSize() const override;

	public:
		uint32_t nAcceptedPacketRequestId = 0;
	};
}
