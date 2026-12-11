#include "PacketWriter.h"
#include <WinSock2.h>
#include "ISerializable.h"

namespace networking
{
	void PacketWriter::Write(IN const uint32_t nValue)
	{
		const auto lValueInternal = htonl(nValue);

		const auto* const pData = reinterpret_cast<const uint8_t*>(&lValueInternal);
		m_oBuffer.insert(m_oBuffer.end(), pData, pData + sizeof(lValueInternal));
	}

	void PacketWriter::Write(IN const uint16_t sValue)
	{
		const auto sValueInternal = htons(sValue);

		const auto* const pData = reinterpret_cast<const uint8_t*>(&sValueInternal);
		m_oBuffer.insert(m_oBuffer.end(), pData, pData + sizeof(sValueInternal));
	}

	void PacketWriter::Write(IN const ISerializable& oObject)
	{
		oObject.Serialize(*this);
	}

	const uint8_t* PacketWriter::GetBufferData() const
	{
		return m_oBuffer.data();
	}

	const size_t PacketWriter::GetBufferSize() const
	{
		return m_oBuffer.size();
	}
}