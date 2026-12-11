#pragma once

#include <Common/Common.h>

namespace networking
{
	class PacketWriter;
	class PacketReader;

	class ISerializable
	{
	protected:
		ISerializable() = default;
	public:
		virtual ~ISerializable() = default;

	public:
		virtual bool Serialize(IN PacketWriter& oWriter) const PURE;
		virtual bool Deserialize(IN PacketReader& oReader) PURE;

		virtual size_t GetPacketSize() const PURE;
	};
 }