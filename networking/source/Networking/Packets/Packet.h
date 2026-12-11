#pragma once

#include "PacketHeader.h"
#include "../Serialization/ISerializable.h"

namespace networking
{
	class PacketWriter;
	class PacketReader;

	class Packet : public ISerializable
	{
	protected:
		Packet() = default;

	public:
		virtual ~Packet() = default;

	public:
		virtual bool Serialize(IN PacketWriter& oWriter) const override;
		virtual bool Deserialize(IN PacketReader& oReader) override;
		virtual size_t GetPacketSize() const override;

	public:
		PacketHeader oPacketHeader;
	};
}