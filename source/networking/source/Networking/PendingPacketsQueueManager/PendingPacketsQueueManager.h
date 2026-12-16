#pragma once

#include <Common/Common.h>
#include <vector>
#include <utility>
#include <map>

namespace networking
{
	struct PendingPacket;
	struct ReceivedPacket;

	using PendingPacketKey = std::pair<uint64_t, __int64>;

	class PendingPacketsQueueManager final : public common::NonCopyableObject
	{
	public:
		PendingPacketsQueueManager();

	public:
		~PendingPacketsQueueManager();

	public:
		void Submit(IN PendingPacket& oPendingPacket);
		void Remove(IN const PendingPacketKey& oPendingPacketKey);

		const std::vector<PendingPacket>& GetPacketsToRetry();

	private:
		std::map<PendingPacketKey, PendingPacket> m_oPendingPacketsQueue;
		std::vector<PendingPacket> m_oPendingPacketsRegisteredForRetry;
	};
}