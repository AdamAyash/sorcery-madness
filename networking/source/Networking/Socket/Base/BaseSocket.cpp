#include "BaseSocket.h"
#include "../../Networking.h"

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

	int BaseSocket::Send(IN const char* pMessageBuffer, IN const int nMessageBufferSizeInBytes, 
		IN const SocketAddress* pSocketAddress /*= nullptr*/) const
	{
		if (m_oSocket == INVALID_SOCKET)
		{
			LOG_ERROR("Closed or corrupted socket.");
			return SOCKET_ERROR;
		}

		if (nMessageBufferSizeInBytes <= 0)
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
			pMessageBuffer,
			nMessageBufferSizeInBytes,
			0,
			&pSocketAddress->Get(),
			pSocketAddress->Size()
		);

		return nBytesSent;
	}


	int BaseSocket::Receive(OUT char* pMessageBuffer, OUT SocketAddress* pSenderAddress /*= nullptr*/) const
	{
		if (m_oSocket == INVALID_SOCKET)
		{
			LOG_ERROR("Closed or corrupted socket.");
			return SOCKET_ERROR;
		}

		sockaddr oAddressFrom {};
		int nAddressFromSizeInBytes = sizeof(oAddressFrom);

		const int bytesReceived = recvfrom(m_oSocket, 
			pMessageBuffer, 
			n_MAX_PACKET_SIZE, 
			0, 
			&oAddressFrom, 
			&nAddressFromSizeInBytes);

		if (pSenderAddress)
			pSenderAddress->Set(oAddressFrom);

		return bytesReceived;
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