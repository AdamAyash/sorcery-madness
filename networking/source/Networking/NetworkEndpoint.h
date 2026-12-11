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
#include "Serialization/PacketWriter.h"
#include "Serialization/PacketReader.h"
#include "Version/ProtocolVersion.h"
#include "Socket/Base/BaseSocket.h"

namespace networking
{
	template <class TSocket>
	class NetworkEndpoint : public common::NonCopyableObject
	{
		static_assert(std::is_convertible_v<TSocket *, BaseSocket *>,
					  "TSocket must publicly inherit from BaseSocket");

	protected:
		NetworkEndpoint(IN const std::string &strIpAddress, IN const std::string &strPort)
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
			LOG_INFO("Protocol version: {0}", networking::ProtocolVersion::GetVersion());

			m_oWinsockContext = common::CreateScope<networking::WinsockContext>();
			if (!m_oWinsockContext->Initialize())
			{
				LOG_ERROR("An error occurred while initializing winsock context");
				return false;
			}

			return true;
		}

		virtual bool ProcessPacket(const IN ReceivedPacket& oReceivedPacket) PURE;

	public:
		bool SendPacket(IN Packet& oPacket, IN const SocketAddress *pSocketAddress = nullptr)
		{
			PacketHeader& oPacketHeader = oPacket.oPacketHeader;

			if (oPacketHeader.nRequestId <= 0)
				oPacketHeader.nRequestId = m_nnNextRequestId++;

			PacketWriter oPacketWriter;
			oPacket.Serialize(oPacketWriter);

			const uint8_t* pPacketData = oPacketWriter.GetBufferData();
			if (!pPacketData)
			{
				LOG_ERROR("An error occurred while serializing packet: {0}", GetPacketName(oPacketHeader.ePacketType));
				return false;
			}

			if (oPacketHeader.ePacketSendStrategy == PacketSendStrategy::Reliable)
			{
				PendingPacket oPendingPacket;
				oPendingPacket.nRequestId = oPacketHeader.nRequestId;
				oPendingPacket.ePacketType = oPacketHeader.ePacketType;
				oPendingPacket.eRetryPolicy = oPacketHeader.eRetryPolicy;
				oPendingPacket.oPacketSerializedData = std::vector<uint8_t>(pPacketData, pPacketData + oPacketWriter.GetBufferSize());
				oPendingPacket.oDestinationAddress = pSocketAddress ? *pSocketAddress : m_oSocket->GetAddress();

				m_oPendingPacketsQueueManager.Submit(oPendingPacket);
			}

			if (!SendPacketInternal(pPacketData, oPacketWriter.GetBufferSize(), pSocketAddress))
			{
				// TODO LOG
				return false;
			}

			LOG_DEBUG(
				"Packet sent | Type: {0} | RequestId: {1} | Size: {2} bytes",
				GetPacketName(oPacketHeader.ePacketType),
				oPacketHeader.nRequestId,
				oPacketWriter.GetBufferSize());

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

				PacketReader oPacketReader(oPacketData);

				PacketHeader oPacketHeader;
				if (!ValidatePacketHeader(nBytesReceived))
				{
					LOG_ERROR("The received packet is corrupted: {0}", GetPacketName(oPacketHeader.ePacketType));
					continue;
				}

				if (!oPacketHeader.Deserialize(oPacketReader))
				{
					//TODO LOG
					continue;
				}

				if (oPacketHeader.ePacketType == PacketTypes::Accept)
				{
					oPacketReader.Reset();

					 AcceptPacket oAcceptPacket;
					 if (!oAcceptPacket.Deserialize(oPacketReader))
					 {
						 //TODO LOG
						 continue;
					 }

					const PendingPacketKey oPendingPacketKey = std::make_pair(oClientAddress.GetUniqueId(),
						oAcceptPacket.nAcceptedPacketRequestId);

					m_oPendingPacketsQueueManager.Remove(oPendingPacketKey);
					continue;
				}

				if (m_RecievedPacketsHistory.IsPacketInHistory(oClientAddress, oPacketHeader.nRequestId))
				{
					LOG_WARN(
						"Duplicate packet ignored | Type: {0} | RequestId: {1} | From: {2}",
						GetPacketName(oPacketHeader.ePacketType),
						oPacketHeader.nRequestId,
						oClientAddress.GetIpAddress());

					continue;
				}

				LOG_DEBUG(
					"Received packet | Type: {0} | RequestId: {1} | Size: {2} bytes | From: {3}",
					GetPacketName(oPacketHeader.ePacketType),
					oPacketHeader.nRequestId,
					nBytesReceived,
					oClientAddress.GetIpAddress());

				ReceivedPacket oReceivedPacket;
				oReceivedPacket.nRequestId = oPacketHeader.nRequestId;
				oReceivedPacket.ePacketType = oPacketHeader.ePacketType;
				oReceivedPacket.oSocketAddress = oClientAddress;
				oReceivedPacket.nPacketSize = nBytesReceived;

				oReceivedPacket.oPacketPayload = std::move(oPacketData);

				m_oReceivedPacketsQueue.push_back(oReceivedPacket);
				m_RecievedPacketsHistory.AddToHistory(oClientAddress, oPacketHeader.nRequestId);

				if (oPacketHeader.ePacketSendStrategy == PacketSendStrategy::Reliable)
				{
					AcceptPacket oAcceptPacket;
					oAcceptPacket.nAcceptedPacketRequestId = oPacketHeader.nRequestId;
					SendPacket(oAcceptPacket, &oClientAddress);
				}
			}
		}

		void ProcessPackets()
		{
			for (const auto &oPendingPacket : m_oReceivedPacketsQueue)
			{
				if (!ProcessPacket(oPendingPacket))
					LOG_ERROR("Process packet failed: {0}", GetPacketName(oPendingPacket.ePacketType));
			}

			m_oReceivedPacketsQueue.clear();
		}

		void ProcessPendingPackets()
		{
			const std::vector<PendingPacket> &oPendingPackets = m_oPendingPacketsQueueManager.GetPacketsToRetry();

			for (const auto &oPendingPacket : oPendingPackets)
			{
				const auto nPacketSizeInBytes = static_cast<int>(oPendingPacket.oPacketSerializedData.size());

				if (!SendPacketInternal(oPendingPacket.oPacketSerializedData.data(), nPacketSizeInBytes, &oPendingPacket.oDestinationAddress))
				{
					// TODO LOG
				}

				LOG_DEBUG(
					"Packet sent for retry | Type: {0} | RequestId: {1} | Size: {2} bytes",
					GetPacketName(oPendingPacket.ePacketType),
					oPendingPacket.nRequestId,
					nPacketSizeInBytes);
			}
		}

	private:
		bool ValidatePacketHeader(IN const int nBytesReceived)
		{
			PacketHeader oPacketHeader;
			const auto nPacketSize = oPacketHeader.GetPacketSize();

			if (nBytesReceived < nPacketSize)
			{
				LOG_ERROR("Incomplete packet received | Expected: {0} | Actual: {1}",
						  nPacketSize, nBytesReceived);

				return false;
			}

			return true;
		}

		bool SendPacketInternal(IN const uint8_t *pPacketData, IN const int nPacketSize, IN const SocketAddress *pSocketAddress = nullptr)
		{
			const auto nBytesSent = m_oSocket->Send(pPacketData, nPacketSize, pSocketAddress);

			if (nBytesSent == SOCKET_ERROR)
			{
				LOG_ERROR("Failed to send packet");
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

	private:
		__int64 m_nnNextRequestId = 1;
	};
}