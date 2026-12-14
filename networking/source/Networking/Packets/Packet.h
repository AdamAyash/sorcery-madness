#pragma once

#include "PacketHeader.h"
#include <Common/Common.h>

namespace networking
{
	class PacketWriter;
	class PacketReader;

	class Packet : public common::ISerializable
	{
	protected:
		Packet() = default;

	public:
		virtual ~Packet() = default;

	public:
		virtual bool Serialize(IN common::PacketWriter& oWriter) const override;
		virtual bool Deserialize(IN common::PacketReader& oReader) override;
		virtual size_t GetSize() const override;

	public:
		PacketHeader oPacketHeader;
	};
}