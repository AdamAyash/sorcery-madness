#include "WinsockContext.h"
#include <winsock2.h>
#include <Common/Common.h>
#include "../LogMessages/NetworkingLogMessages.h"

namespace networking
{
	WinsockContext::WinsockContext()
	{
	}

	WinsockContext::~WinsockContext()
	{
		if(m_bIsInitialized)
		WSACleanup();
	}

	bool WinsockContext::Initialize()
	{
		WSADATA oWSAData;
		const int nStartupResult = WSAStartup(MAKEWORD(2, 2), &oWSAData);
		if (nStartupResult != 0)
		{
			LOG_ERROR(NET_LOG_WINSOCK_STARTUP_FAILED, nStartupResult);
			return false;
		}

		m_bIsInitialized = true;

		return true;
	}
}