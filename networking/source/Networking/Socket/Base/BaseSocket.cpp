#include "BaseSocket.h"
#include "../../NetworkingConfig.h"

namespace networking
{
	BaseSocket::BaseSocket(IN const std::string& strDomainAddress, IN const std::string& strPort)
		: m_strDomainAddress(strDomainAddress)
		, m_strPort(strPort)
	{
	}

	BaseSocket:: ~BaseSocket()
	{
		Close();
	}

	bool BaseSocket::Open()
	{
		addrinfo oAddressOptions{};
		oAddressOptions.ai_family = AF_INET;
		oAddressOptions.ai_socktype = SOCK_DGRAM;
		oAddressOptions.ai_protocol = IPPROTO_UDP;

		addrinfo* pAddressResult = nullptr;

		if (0 != getaddrinfo(m_strDomainAddress.c_str(), m_strPort.c_str(), &oAddressOptions, &pAddressResult))
		{
			//TODO ERROR
			return false;
		}

		addrinfo* pAddressIterator = nullptr;
		for (pAddressIterator = pAddressResult; pAddressIterator != nullptr; pAddressIterator = pAddressIterator->ai_next)
		{
			m_oSocket = socket(pAddressIterator->ai_family, pAddressIterator->ai_socktype, pAddressIterator->ai_protocol);
			if (INVALID_SOCKET != m_oSocket)
			{
				u_long ulMode = 1;
				if (SOCKET_ERROR == ioctlsocket(m_oSocket, FIONBIO, &ulMode))
				{
					//TODO ERROR
					continue;
				}

				m_oSocketAddress = SocketAddress(*pAddressIterator);
				break;
			}
		}

		freeaddrinfo(pAddressResult);

		if (m_oSocket == INVALID_SOCKET || m_oSocket == SOCKET_ERROR)
			return false;

		return true;
	}

	int BaseSocket::Send(IN const uint8_t* pData, IN const int nDataSizeInBytes,
		IN const SocketAddress* pSocketAddress /*= nullptr*/) const
	{
		if (m_oSocket == INVALID_SOCKET)
		{
			LOG_ERROR("Closed or corrupted socket.");
			return SOCKET_ERROR;
		}

		if (nDataSizeInBytes <= 0)
		{
			//TODO ERROR
			return SOCKET_ERROR;
		}

		if (!pSocketAddress)
		{
			pSocketAddress = &m_oSocketAddress;
		}

		auto nBytesSent = sendto(
			m_oSocket,
			reinterpret_cast<const char*>(pData),
			nDataSizeInBytes,
			0,
			&pSocketAddress->Get(),
			pSocketAddress->Size()
		);

		return nBytesSent;
	}


	int BaseSocket::Receive(OUT std::vector<uint8_t>& oDataBuffer,
		OUT SocketAddress* pSenderAddress) const
	{
		if (m_oSocket == INVALID_SOCKET)
		{
			LOG_ERROR("Closed or corrupted socket.");
			return SOCKET_ERROR;
		}

		oDataBuffer.resize(n_MAX_PACKET_SIZE);

		sockaddr_in oAddressFrom{};
		int nAddressFromSizeInBytes = sizeof(oAddressFrom);

		const int nBytesReceived = recvfrom(
			m_oSocket,
			reinterpret_cast<char*>(oDataBuffer.data()),
			static_cast<int>(oDataBuffer.size()),
			0,
			reinterpret_cast<sockaddr*>(&oAddressFrom),
			&nAddressFromSizeInBytes
		);

		if (nBytesReceived == SOCKET_ERROR)
		{
			const int nError = WSAGetLastError();

			if (nError != WSAEWOULDBLOCK)
				LOG_ERROR("recvfrom failed. Error: {}", nError);

			oDataBuffer.clear();
			return SOCKET_ERROR;
		}

		oDataBuffer.resize(nBytesReceived);

		if (pSenderAddress)
			pSenderAddress->Set(reinterpret_cast<sockaddr&>(oAddressFrom));

		return nBytesReceived;
	}

	const SocketAddress BaseSocket::GetAddress() const
	{
		return m_oSocketAddress;
	}

	void BaseSocket::Close()
	{
		if (m_oSocket != INVALID_SOCKET)
		{
			closesocket(m_oSocket);
			m_oSocket = INVALID_SOCKET;
		}
	}
}