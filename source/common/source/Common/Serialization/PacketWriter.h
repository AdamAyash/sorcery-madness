#pragma once

#include <vector>
#include <cstdint>

namespace common
{
	class ISerializable;

	class PacketWriter final
	{
	public:
		PacketWriter()  = default;
		~PacketWriter() = default;

	public:
		void WriteInteger(const uint32_t);
		void WriteShort(const uint16_t);
		void WriteFloat(const float fValue);
		void WriteDouble(const double dValue);
		void WriteObject(const ISerializable& oObject);

		const uint8_t* GetBufferData() const;
		const size_t GetBufferSize() const;

	private:
		std::vector<uint8_t> m_oBuffer;
	};
}