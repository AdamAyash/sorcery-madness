#pragma once

#include <Common/Common.h>
#include <vector>
#include <cstdint>

namespace networking
{
	class ISerializable;

	class PacketWriter final : public common::NonCopyableObject
	{
	public:
		PacketWriter()  = default;
		~PacketWriter() = default;

	public:
		void Write(IN const uint32_t);
		void Write(IN const uint16_t);
		void Write(IN const ISerializable& oObject);

		const uint8_t* GetBufferData() const;
		const size_t GetBufferSize() const;

	private:
		std::vector<uint8_t> m_oBuffer;
	};
}