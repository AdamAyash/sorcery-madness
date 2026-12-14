#pragma once 

#include "../Packet.h"

namespace networking
{
	class ConnectionAcceptedPacket final : public Packet
	{
	public:
		ConnectionAcceptedPacket();
		~ConnectionAcceptedPacket();

	public:
		virtual bool Serialize(IN common::PacketWriter& oWriter) const override;
		virtual bool Deserialize(IN common::PacketReader& oReader) override;
		virtual size_t GetSize() const override;

	public:
		uint32_t nSessionId = 0;
	};
}