#include "PacketWriter.h"
#include <WinSock2.h>
#include "ISerializable.h"

namespace common
{
	void PacketWriter::WriteInteger(const uint32_t nValue)
	{
		const auto lValueInternal = htonl(nValue);

		const auto* const pData = reinterpret_cast<const uint8_t*>(&lValueInternal);
		m_oBuffer.insert(m_oBuffer.end(), pData, pData + sizeof(lValueInternal));
	}

	void PacketWriter::WriteShort(const uint16_t sValue)
	{
		const auto sValueInternal = htons(sValue);

		const auto* const pData = reinterpret_cast<const uint8_t*>(&sValueInternal);
		m_oBuffer.insert(m_oBuffer.end(), pData, pData + sizeof(sValueInternal));
	}

	void PacketWriter::WriteFloat(const float fValue)
	{
		const auto nValueInternal = htonf(fValue);

		const auto* const pData = reinterpret_cast<const uint8_t*>(&nValueInternal);
		m_oBuffer.insert(m_oBuffer.end(), pData, pData + sizeof(nValueInternal));
	}

	void PacketWriter::WriteDouble(const double dValue)
	{
		const auto dValueInternal = htond(dValue);

		const auto* const pData = reinterpret_cast<const uint8_t*>(&dValueInternal);
		m_oBuffer.insert(m_oBuffer.end(), pData, pData + sizeof(dValueInternal));
	}

	void PacketWriter::WriteObject(const ISerializable& oObject)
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