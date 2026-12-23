#pragma once

#include <Common/Common.h>
#include <vector>
#include "RevievedPacketsHistory/RecievedPacketsHistory.h"
#include "PendingPacketsQueueManager/PendingPacketsQueueManager.h"
#include "Packets/Impementations/AcceptPacket.h"
#include "Packets/PendingPacket.h"
#include "Packets/ReceivedPacket.h"
#include "WinsockContext/WinsockContext.h"
#include "Socket/SocketAddress.h"
#include "NetworkingConfig.h"
#include "Version/ProtocolVersion.h"
#include "Socket/Base/BaseSocket.h"
#include "LogMessages/NetworkingLogMessages.h"
#include "Packets/PacketDetails.h"
#include <Common/Random/UUID.h>

namespace networking
{
	template <class TSocket>
	class NetworkEndpoint : public common::NonCopyableObject
	{
		static_assert(std::is_convertible_v<TSocket*, BaseSocket*>,
			"TSocket must publicly inherit from BaseSocket");

	protected:
		NetworkEndpoint(IN const std::string& strIpAddress, IN const std::string& strPort)
			: m_strIpAddress(strIpAddress), m_strPort(strPort)
		{
		}

	public:
		virtual ~NetworkEndpoint()
		{
		}

	public:
		virtual bool Start()
		{
			LOG_INFO(NET_LOG_PROTOCOL_VERSION, networking::ProtocolVersion::GetVersion());

			m_oWinsockContext = common::CreateScope<networking::WinsockContext>();
			if (!m_oWinsockContext->Initialize())
			{
				LOG_ERROR(NET_LOG_WINSOCK_INIT_FAILED);
				return false;
			}

			return true;
		}

	public:
		bool SendPacket(IN Packet& oPacket, IN const SocketAddress* pSocketAddress = nullptr)
		{
			PacketHeader& oPacketHeader = oPacket.oPacketHeader;

			if (oPacketHeader.nRequestId <= 0)
				oPacketHeader.nRequestId = common::UUID();

			common::PacketWriter oPacketWriter;
			oPacket.Serialize(oPacketWriter);

			const uint8_t* pPacketData = oPacketWriter.GetBufferData();
			if (!pPacketData)
			{
				LOG_ERROR(NET_LOG_PACKET_SERIALIZE_FAILED, GetPacketName(oPacketHeader.ePacketType), oPacketHeader.nRequestId);
				return false;
			}

			if (oPacketWriter.GetBufferSize() > n_MAX_PACKET_SIZE)
			{
				//TODO LOG
				return false;
			}

			const PacketDetails oPacketDetails = GetPacketDetails(oPacket.oPacketHeader.ePacketType);

			if (oPacketDetails.ePacketSendStrategy == PacketSendStrategy::Reliable)
			{
				PendingPacket oPendingPacket;
				oPendingPacket.nRequestId = oPacketHeader.nRequestId;
				oPendingPacket.ePacketType = oPacketHeader.ePacketType;
				oPendingPacket.eRetryPolicy = oPacketDetails.ePacketRetryPolicy;
				oPendingPacket.oPacketSerializedData = std::vector<uint8_t>(pPacketData, pPacketData + oPacketWriter.GetBufferSize());
				oPendingPacket.oDestinationAddress = pSocketAddress ? *pSocketAddress : m_oSocket->GetAddress();

				m_oPendingPacketsQueueManager.Submit(oPendingPacket);
			}

			const SocketAddress& oDestinationAddress = pSocketAddress ? *pSocketAddress : m_oSocket->GetAddress();

			if (!SendPacketInternal(pPacketData, oPacketWriter.GetBufferSize(), pSocketAddress))
			{
				LOG_ERROR(NET_LOG_PACKET_SEND_FAILED,
					GetPacketName(oPacketHeader.ePacketType),
					oPacketHeader.nRequestId,
					oDestinationAddress.ToString());

				return false;
			}

			/*LOG_DEBUG(NET_LOG_PACKET_SENT,
				GetPacketName(oPacketHeader.ePacketType),
				oPacketHeader.nRequestId,
				oPacketWriter.GetBufferSize(),
				oDestinationAddress.ToString());*/

			return true;
		}

	protected:
		void ReceivePackets()
		{
			while (true)
			{
				std::vector<uint8_t> oPacketData{};
				SocketAddress oClientAddress;

				const auto nBytesReceived = m_oSocket->Receive(oPacketData, &oClientAddress);
				if (nBytesReceived == SOCKET_ERROR)
				{
					auto nNetworkError = WSAGetLastError();

					if (nNetworkError == WSAEWOULDBLOCK)
						break;

					return;
				}

				if (nBytesReceived == WSAECONNRESET)
					continue;
				
				if (!ValidatePacketHeader(nBytesReceived))
				{
					LOG_WARN(NET_LOG_PACKET_DROPPED_INVALID_HEADER, nBytesReceived, oClientAddress.ToString());
					continue;
				}

				PacketHeader oPacketHeader;
				common::PacketReader oPacketReader(oPacketData);

				if (!oPacketHeader.Deserialize(oPacketReader))
				{
					LOG_WARN(NET_LOG_PACKET_DROPPED_INVALID_HEADER, nBytesReceived, oClientAddress.ToString());
					continue;
				}

				if (oPacketHeader.ePacketType == PacketTypes::Accept)
				{
					oPacketReader.Reset();

					AcceptPacket oAcceptPacket;
					if (!oAcceptPacket.Deserialize(oPacketReader))
					{
						LOG_WARN(NET_LOG_PACKET_DROPPED_INVALID_PAYLOAD,
							GetPacketName(oPacketHeader.ePacketType),
							oPacketHeader.nRequestId,
							oClientAddress.ToString());

						continue;
					}

					const PendingPacketKey oPendingPacketKey = std::make_pair(oClientAddress.GetUniqueId(),
						oAcceptPacket.nAcceptedPacketRequestId);

					m_oPendingPacketsQueueManager.Remove(oPendingPacketKey);
					continue;
				}

				if (m_RecievedPacketsHistory.IsPacketInHistory(oClientAddress, oPacketHeader.nRequestId))
				{
					LOG_WARN(NET_LOG_PACKET_DUPLICATE,
						GetPacketName(oPacketHeader.ePacketType),
						oPacketHeader.nRequestId,
						oClientAddress.ToString());

					continue;
				}

				/*LOG_DEBUG(NET_LOG_PACKET_RECEIVED,
					GetPacketName(oPacketHeader.ePacketType),
					oPacketHeader.nRequestId,
					nBytesReceived,
					oClientAddress.ToString());*/

				ReceivedPacket oReceivedPacket;
				oReceivedPacket.nRequestId = oPacketHeader.nRequestId;
				oReceivedPacket.ePacketType = oPacketHeader.ePacketType;
				oReceivedPacket.oSocketAddress = oClientAddress;
				oReceivedPacket.nPacketSize = nBytesReceived;

				oReceivedPacket.oPacketPayload = std::move(oPacketData);

				m_oReceivedPacketsQueue.push_back(oReceivedPacket);

				m_RecievedPacketsHistory.AddToHistory(oClientAddress, oPacketHeader.nRequestId);

				const PacketDetails oPacketDetails = GetPacketDetails(oReceivedPacket.ePacketType);
				if (oPacketDetails.ePacketSendStrategy == PacketSendStrategy::Reliable)
				{
					AcceptPacket oAcceptPacket;
					oAcceptPacket.nAcceptedPacketRequestId = oPacketHeader.nRequestId;
					SendPacket(oAcceptPacket, &oClientAddress);
				}
			}
		}

		void ProcessPackets()
		{
			for (const auto& oPendingPacket : m_oReceivedPacketsQueue)
			{
				if (!ProcessPacket(oPendingPacket))
				{
					LOG_WARN(NET_LOG_PACKET_PROCESS_FAILED,
						GetPacketName(oPendingPacket.ePacketType),
						oPendingPacket.nRequestId,
						oPendingPacket.oSocketAddress.ToString());
				}
			}

			m_oReceivedPacketsQueue.clear();
		}

		void ProcessPendingPackets()
		{
			const std::vector<PendingPacket>& oPendingPackets = m_oPendingPacketsQueueManager.GetPacketsToRetry();

			for (const auto& oPendingPacket : oPendingPackets)
			{
				const auto nPacketSizeInBytes = static_cast<int>(oPendingPacket.oPacketSerializedData.size());

				if (!SendPacketInternal(oPendingPacket.oPacketSerializedData.data(), nPacketSizeInBytes, &oPendingPacket.oDestinationAddress))
				{
					LOG_ERROR(NET_LOG_PACKET_RESEND_FAILED,
						GetPacketName(oPendingPacket.ePacketType),
						oPendingPacket.nRequestId,
						oPendingPacket.oDestinationAddress.ToString());

					continue;
				}

				LOG_DEBUG(NET_LOG_PACKET_RESENT,
					GetPacketName(oPendingPacket.ePacketType),
					oPendingPacket.nRequestId,
					nPacketSizeInBytes,
					oPendingPacket.oDestinationAddress.ToString());
			}
		}

	private:
		virtual bool ProcessPacket(const IN ReceivedPacket& oReceivedPacket) PURE;

		bool ValidatePacketHeader(IN const int nBytesReceived)
		{
			PacketHeader oPacketHeader;
			const auto nPacketSize = oPacketHeader.GetSize();

			if (nBytesReceived < nPacketSize)
			{
				LOG_WARN(NET_LOG_PACKET_TOO_SHORT_FOR_HEADER, nPacketSize, nBytesReceived);
				return false;
			}

			return true;
		}

		bool SendPacketInternal(IN const uint8_t* pPacketData, IN const int nPacketSize, IN const SocketAddress* pSocketAddress = nullptr)
		{
			const auto nBytesSent = m_oSocket->Send(pPacketData, nPacketSize, pSocketAddress);

			if (nBytesSent == SOCKET_ERROR)
			{
				const int nError = WSAGetLastError();
				const SocketAddress& oDestinationAddress = pSocketAddress ? *pSocketAddress : m_oSocket->GetAddress();
				LOG_ERROR(NET_LOG_SOCKET_SEND_FAILED, nPacketSize, oDestinationAddress.ToString(), nError);

				return false;
			}

			return true;
		}

	protected:
		const std::string m_strIpAddress;
		const std::string m_strPort;

		common::Scope<networking::WinsockContext> m_oWinsockContext = nullptr;
		common::Scope<TSocket> m_oSocket = nullptr;

		std::vector<networking::ReceivedPacket> m_oReceivedPacketsQueue;

		RecievedPacketsHistory m_RecievedPacketsHistory;
		PendingPacketsQueueManager m_oPendingPacketsQueueManager;
	};
}