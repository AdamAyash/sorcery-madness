#pragma once

#include <Common/Common.h>
#include <unordered_map>
#include <deque>
#include "../Socket/SocketAddress.h"

namespace networking
{
	class RecievedPacketsHistory final : public common::NonCopyableObject
	{
	public:
		RecievedPacketsHistory();
		~RecievedPacketsHistory();

	public:
		bool IsPacketInHistory(IN const SocketAddress& oClientAddress, IN const __int64 nnRequestId) const;
		void AddToHistory(IN const SocketAddress& oClientAddress, IN const __int64 nnRequestId);

	private:
		std::unordered_map<uint64_t, std::deque<__int64>> m_oReceivedPacketsHistoryMap;
	};
}