#include "SocketAddress.h"

namespace networking
{
	SocketAddress::SocketAddress(IN const addrinfo& oRawSocketAddress)
	{
		m_oRawSocketAddress = *oRawSocketAddress.ai_addr;
		m_nSizeInBytes = static_cast<int>(oRawSocketAddress.ai_addrlen);
	}

	bool SocketAddress::operator==(const SocketAddress& oOtherSocketAddress) const
	{
		const auto* pAddress = reinterpret_cast<const sockaddr_in*>(&m_oRawSocketAddress);
		const auto* pOtherAddress = reinterpret_cast<const sockaddr_in*>(&oOtherSocketAddress.m_oRawSocketAddress);

		return pAddress->sin_addr.s_addr == pOtherAddress->sin_addr.s_addr &&
			pAddress->sin_port == pOtherAddress->sin_port;
	}

	const sockaddr& SocketAddress::Get() const
	{
		return m_oRawSocketAddress;
	}

	void SocketAddress::Set(IN const sockaddr& oSocketAddress)
	{
		m_oRawSocketAddress = oSocketAddress;
		m_nSizeInBytes = static_cast<int>(sizeof(oSocketAddress));
	}

	const int SocketAddress::Size() const
	{
		return m_nSizeInBytes;
	}

	const std::string SocketAddress::GetIpAddress() const
	{
		char szIpAddress[INET6_ADDRSTRLEN]{};

		const auto* ipv4Address = reinterpret_cast<const sockaddr_in*>(&m_oRawSocketAddress);

		if (inet_ntop(AF_INET, &ipv4Address->sin_addr, szIpAddress, sizeof(szIpAddress)) == nullptr)
			return std::string();

		return std::string(szIpAddress);
	}

	const std::string SocketAddress::ToString() const
	{
		const auto* pIpv4Address = reinterpret_cast<const sockaddr_in*>(&m_oRawSocketAddress);
		return GetIpAddress() + ":" + std::to_string(ntohs(pIpv4Address->sin_port));
	}

	uint64_t SocketAddress::GetUniqueId() const
	{
		const auto* pRawSocketAddress = reinterpret_cast<const sockaddr_in*>(&m_oRawSocketAddress);
		return (static_cast<uint64_t>(pRawSocketAddress->sin_addr.s_addr) << 16) | pRawSocketAddress->sin_port;
	}
}