#pragma once

#include <Common/Common.h>
#include <vector>
#include <cstdint>

namespace networking
{
	class ISerializable;

	class PacketReader final : public common::NonCopyableObject
	{
	public:
		PacketReader(const IN std::vector<uint8_t>& oBuffer);
		~PacketReader() = default;

	public:
		bool ReadInteger(OUT uint32_t& nValue);
		bool ReadShort(OUT uint16_t& sValue);
		bool Read(OUT ISerializable& oObject);

		void Reset();

	private:
		bool IsAtEnd() const;

	private:
		size_t m_nBufferOffset = 0;
		std::vector<uint8_t> m_oBuffer;
	};
}