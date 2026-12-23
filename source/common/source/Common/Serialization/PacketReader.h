#pragma once

#include <vector>
#include <cstdint>
#include "../Common.h"

namespace common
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
		bool ReadFloat(OUT float& fValue);
		bool ReadDouble(OUT double& dValue);
		bool ReadObject(OUT ISerializable& oObject);

		void Reset();

	private:
		bool IsAtEnd() const;

	private:
		size_t m_nBufferOffset = 0;
		std::vector<uint8_t> m_oBuffer{};
	};
}