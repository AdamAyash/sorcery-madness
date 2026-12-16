#pragma once

namespace common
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
		virtual bool Serialize(IN PacketWriter& oWriter) const = 0;
		virtual bool Deserialize(IN PacketReader& oReader) = 0;

		virtual size_t GetSize() const = 0;
	};
 }