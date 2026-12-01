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
		auto& oPacketsHistory = m_oReceivedPacketsHistoryMap.find(oClientAddress.GetUniqueId())->second;

		for (const auto& oPacketHistoryIterator : oPacketsHistory)
		{
			if (oPacketHistoryIterator == nnRequestId)
				return true;
		}

		return false;
	}

	void RecievedPacketsHistory::AddToHistory(IN const SocketAddress& oClientAddress, IN const __int64 nnRequestId)
	{
		auto& oPacketsHistory = m_oReceivedPacketsHistoryMap.find(oClientAddress.GetUniqueId())->second;
		if (oPacketsHistory.size() >= n_RECEIVED_HISTORY_SIZE)
			oPacketsHistory.pop_front();

		oPacketsHistory.push_back(nnRequestId);
	}
}

