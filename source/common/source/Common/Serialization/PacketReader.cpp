#include "PacketReader.h"
#include <WinSock2.h>
#include "ISerializable.h"

namespace common
{
	PacketReader::PacketReader(const IN std::vector<uint8_t>& oBuffer)
		: m_oBuffer(oBuffer)
	{
	}

	bool PacketReader::ReadInteger(OUT uint32_t& nValue)
	{
		if (IsAtEnd())
		{
			LOG_WARN(COMMON_LOG_READER_AT_END, m_nBufferOffset, m_oBuffer.size());
			return false;
		}

		if (m_oBuffer.size() - m_nBufferOffset < sizeof(uint32_t))
		{
			LOG_WARN(COMMON_LOG_READER_NOT_ENOUGH_DATA, sizeof(uint32_t), m_nBufferOffset, m_oBuffer.size());
			return false;
		}

		uint32_t nNetworkValue = 0;

		std::memcpy(&nNetworkValue,m_oBuffer.data() + m_nBufferOffset,sizeof(uint32_t));

		nValue = ntohl(nNetworkValue);

		m_nBufferOffset += sizeof(uint32_t);

		return true;
	}

	bool PacketReader::ReadShort(OUT uint16_t& sValue)
	{
		if (IsAtEnd())
		{
			LOG_WARN(COMMON_LOG_READER_AT_END, m_nBufferOffset, m_oBuffer.size());
			return false;
		}

		if (m_oBuffer.size() - m_nBufferOffset < sizeof(uint16_t))
		{
			LOG_WARN(COMMON_LOG_READER_NOT_ENOUGH_DATA, sizeof(uint16_t), m_nBufferOffset, m_oBuffer.size());
			return false;
		}

		uint16_t sNetworkValue = 0;

		std::memcpy(&sNetworkValue, m_oBuffer.data() + m_nBufferOffset, sizeof(uint16_t));

		sValue = ntohs(sNetworkValue);

		m_nBufferOffset += sizeof(uint16_t);

		return true;
	}

	bool PacketReader::ReadFloat(OUT float& fValue)
	{
		if (IsAtEnd())
		{
			LOG_WARN(COMMON_LOG_READER_AT_END, m_nBufferOffset, m_oBuffer.size());
			return false;
		}

		if (m_oBuffer.size() - m_nBufferOffset < sizeof(uint32_t))
		{
			LOG_WARN(COMMON_LOG_READER_NOT_ENOUGH_DATA, sizeof(uint32_t), m_nBufferOffset, m_oBuffer.size());
			return false;
		}

		uint32_t nNetworkValue = 0;

		std::memcpy(&nNetworkValue, m_oBuffer.data() + m_nBufferOffset, sizeof(uint32_t));

		fValue = ntohf(nNetworkValue);

		m_nBufferOffset += sizeof(uint32_t);

		return true;
	}

	bool PacketReader::ReadDouble(OUT double& dValue)
	{
		if (IsAtEnd())
		{
			LOG_WARN(COMMON_LOG_READER_AT_END, m_nBufferOffset, m_oBuffer.size());
			return false;
		}

		if (m_oBuffer.size() - m_nBufferOffset < sizeof(uint64_t))
		{
			LOG_WARN(COMMON_LOG_READER_NOT_ENOUGH_DATA, sizeof(uint64_t), m_nBufferOffset, m_oBuffer.size());
			return false;
		}

		uint64_t lNetworkValue = 0;

		std::memcpy(&lNetworkValue, m_oBuffer.data() + m_nBufferOffset, sizeof(uint64_t));

		dValue = ntohd(lNetworkValue);

		m_nBufferOffset += sizeof(uint64_t);

		return true;
	}

	bool PacketReader::ReadObject(OUT ISerializable& oObject)
	{
		if (IsAtEnd())
		{
			LOG_WARN(COMMON_LOG_READER_AT_END, m_nBufferOffset, m_oBuffer.size());
			return false;
		}

		if (!oObject.Deserialize(*this))
			return false;

		return true;
	}

	void PacketReader::Reset()
	{
		m_nBufferOffset = 0;
	}

	bool PacketReader::IsAtEnd() const
	{
		return m_nBufferOffset >= m_oBuffer.size();
	}
}