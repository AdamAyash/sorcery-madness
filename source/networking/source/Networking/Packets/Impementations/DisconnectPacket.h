#pragma once

#include "../Packet.h"

namespace networking
{
	class DisconnectPacket : public Packet
	{
	public:
		DisconnectPacket();
		~DisconnectPacket();

	public:
		bool Serialize(IN common::PacketWriter& oWriter) const override;
		bool Deserialize(IN common::PacketReader& oReader) override;
		size_t GetSize() const override;
	};
}