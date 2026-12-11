#pragma once 

#include "../Packet.h"
#include "../../Serialization/PacketWriter.h"
#include "../../Serialization/PacketReader.h"

namespace networking
{
	class ConnectionAcceptedPacket final : public Packet
	{
	public:
		ConnectionAcceptedPacket();
		~ConnectionAcceptedPacket();

	public:
		virtual bool Serialize(IN PacketWriter& oWriter) const override;
		virtual bool Deserialize(IN PacketReader& oReader) override;
		virtual size_t GetPacketSize() const override;

	public:
		uint32_t nSessionId = 0;
	};
}