#include "PendingPacketsQueueManager.h"
#include "../Packets/PendingPacket.h"
#include "../Packets/ReceivedPacket.h"
#include "../NetworkingConfig.h"

namespace networking
{
	PendingPacketsQueueManager::PendingPacketsQueueManager()
	{
	}

	PendingPacketsQueueManager::~PendingPacketsQueueManager()
	{
	}

	void PendingPacketsQueueManager::Submit(IN PendingPacket& oPendingPacket)
	{
		const PendingPacketKey oPendingPacketKey = std::make_pair(oPendingPacket.oDestinationAddress.GetUniqueId(),
			oPendingPacket.oPacketHeader.nnRequestId);

		oPendingPacket.oLastSentTimeStamp = common::Clock::now();
		m_oPendingPacketsQueue[oPendingPacketKey] = oPendingPacket;
	}

	void PendingPacketsQueueManager::Remove(IN const const PendingPacketKey& oPendingPacketKey)
	{
		m_oPendingPacketsQueue.erase(oPendingPacketKey);
	}

	const std::vector<PendingPacket>& PendingPacketsQueueManager::GetPacketsToRetry()
	{
		m_oPendingPacketsRegisteredForRetry.clear();

		for (auto pendingPacketIterator = m_oPendingPacketsQueue.begin(); 
			pendingPacketIterator != m_oPendingPacketsQueue.end();)
		{
			if (pendingPacketIterator->second.sRetryCount >= n_MAX_PACKET_RETRY_COUNT)
			{
				LOG_WARN("Packet #{0} dropped after {1} retries", pendingPacketIterator->first.second, n_MAX_PACKET_RETRY_COUNT);
				pendingPacketIterator = m_oPendingPacketsQueue.erase(pendingPacketIterator);
				continue;
			}

			const auto oCurrentTimeStamp = std::chrono::steady_clock::now();
			const std::chrono::seconds oPacketRetryTimeoutInSeconds(pendingPacketIterator->second.nPacketRetryTimeoutInSeconds);

			if (oCurrentTimeStamp - pendingPacketIterator->second.oLastSentTimeStamp >= oPacketRetryTimeoutInSeconds)
			{
				if (pendingPacketIterator->second.nPacketRetryTimeoutInSeconds >= n_MAX_PACKET_RETRY_TIMEOUT_IN_SECONDS_FOR_UNLIMITED_POLICY)
				{
					pendingPacketIterator = m_oPendingPacketsQueue.erase(pendingPacketIterator);
					continue;
				}

				if (pendingPacketIterator->second.oPacketHeader.eRetryPolicy == PacketRetryPolicy::Unlimited)
				{
					pendingPacketIterator->second.nPacketRetryTimeoutInSeconds += 2;
				}
				else 
				{
					pendingPacketIterator->second.sRetryCount++;
				}

				pendingPacketIterator->second.oLastSentTimeStamp = oCurrentTimeStamp;
				m_oPendingPacketsRegisteredForRetry.push_back(pendingPacketIterator->second);
			}

			pendingPacketIterator++;
		}

		return m_oPendingPacketsRegisteredForRetry;
	}
}