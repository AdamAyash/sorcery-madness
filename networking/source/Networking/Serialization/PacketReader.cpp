#include "PacketReader.h"
#include <WinSock2.h>
#include "ISerializable.h"

namespace networking
{
	PacketReader::PacketReader(const IN std::vector<uint8_t>& oBuffer)
		: m_oBuffer(oBuffer)
	{
	}

	bool PacketReader::ReadInteger(OUT uint32_t& nValue)
	{
		if (IsAtEnd())
		{
			//TODO LOG
			return false;
		}

		if (m_oBuffer.size() - m_nBufferOffset < sizeof(uint32_t))
		{
			//TODO LOG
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
			//TODO LOG
			return false;
		}

		if (m_oBuffer.size() - m_nBufferOffset < sizeof(uint16_t))
		{
			//TODO LOG
			return false;
		}

		uint16_t sNetworkValue = 0;

		std::memcpy(&sNetworkValue, m_oBuffer.data() + m_nBufferOffset, sizeof(uint16_t));

		sValue = ntohs(sNetworkValue);

		m_nBufferOffset += sizeof(uint16_t);

		return true;
	}

	bool PacketReader::Read(OUT ISerializable& oObject)
	{
		if (IsAtEnd())
		{
			//TODO LOG
			LOG_ERROR("");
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