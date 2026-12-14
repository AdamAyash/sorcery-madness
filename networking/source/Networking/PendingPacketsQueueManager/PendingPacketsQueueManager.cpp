#include "PendingPacketsQueueManager.h"
#include "../Packets/PendingPacket.h"
#include "../Packets/ReceivedPacket.h"
#include "../NetworkingConfig.h"
#include "../LogMessages/NetworkingLogMessages.h"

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
			oPendingPacket.nRequestId);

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
				LOG_WARN(NET_LOG_PACKET_DROPPED_AFTER_RETRIES,
					n_MAX_PACKET_RETRY_COUNT,
					GetPacketName(pendingPacketIterator->second.ePacketType),
					pendingPacketIterator->second.nRequestId,
					pendingPacketIterator->second.oDestinationAddress.ToString());

				pendingPacketIterator = m_oPendingPacketsQueue.erase(pendingPacketIterator);
				continue;
			}

			const auto oCurrentTimeStamp = std::chrono::steady_clock::now();
			const std::chrono::seconds oPacketRetryTimeoutInSeconds(pendingPacketIterator->second.nPacketRetryTimeoutInSeconds);

			if (oCurrentTimeStamp - pendingPacketIterator->second.oLastSentTimeStamp >= oPacketRetryTimeoutInSeconds)
			{
				if (pendingPacketIterator->second.eRetryPolicy == PacketRetryPolicy::Limited &&
					pendingPacketIterator->second.nPacketRetryTimeoutInSeconds >= n_MAX_PACKET_RETRY_TIMEOUT_IN_SECONDS_FOR_UNLIMITED_POLICY)
				{
					LOG_WARN(NET_LOG_PACKET_DROPPED_AFTER_TIMEOUT,
						pendingPacketIterator->second.nPacketRetryTimeoutInSeconds,
						GetPacketName(pendingPacketIterator->second.ePacketType),
						pendingPacketIterator->second.nRequestId,
						pendingPacketIterator->second.oDestinationAddress.ToString());

					pendingPacketIterator = m_oPendingPacketsQueue.erase(pendingPacketIterator);
					continue;
				}

				if (pendingPacketIterator->second.eRetryPolicy == PacketRetryPolicy::Unlimited)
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