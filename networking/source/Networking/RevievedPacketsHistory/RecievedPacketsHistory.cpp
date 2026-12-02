#include "RecievedPacketsHistory.h"
#include "../NetworkingConfig.h"

namespace networking
{
	RecievedPacketsHistory::RecievedPacketsHistory()
	{
	}

	RecievedPacketsHistory::~RecievedPacketsHistory()
	{
	}

	bool RecievedPacketsHistory::IsPacketInHistory(IN const SocketAddress& oClientAddress, IN const __int64 nnRequestId) const
	{
		const auto& oPacketsHistoryIterator = m_oReceivedPacketsHistoryMap.find(oClientAddress.GetUniqueId());
		if (oPacketsHistoryIterator == m_oReceivedPacketsHistoryMap.end())
			return false;

		auto& oPacketsHistory = oPacketsHistoryIterator->second;

		for (const auto& oPacketHistoryIterator : oPacketsHistory)
		{
			if (oPacketHistoryIterator == nnRequestId)
				return true;
		}

		return false;
	}

	void RecievedPacketsHistory::AddToHistory(IN const SocketAddress& oClientAddress, IN const __int64 nnRequestId)
	{
		const auto& oPacketsHistoryIterator = m_oReceivedPacketsHistoryMap.find(oClientAddress.GetUniqueId());
		if (oPacketsHistoryIterator == m_oReceivedPacketsHistoryMap.end())
		{
			m_oReceivedPacketsHistoryMap[oClientAddress.GetUniqueId()] = {};
			m_oReceivedPacketsHistoryMap[oClientAddress.GetUniqueId()].push_back(nnRequestId);
			return;
		}

		auto& oPacketsHistory = oPacketsHistoryIterator->second;

		if (oPacketsHistory.size() >= n_RECEIVED_HISTORY_SIZE)
			oPacketsHistory.pop_front();

		oPacketsHistory.push_back(nnRequestId);
	}
}

