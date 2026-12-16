#include "SessionManager.h"
#include "Session.h"
#include <Networking/NetworkingConfig.h>
#include "../LogMessages/ServerLogMessages.h"

SessionManager::SessionManager()
{
}

SessionManager::~SessionManager()
{
}

std::optional<int> SessionManager::FindByAddress(const IN networking::SocketAddress& oClientSocketAddress) const
{
	for (auto oClientSessionIterator = m_oClientSessionsMap.begin(); oClientSessionIterator != m_oClientSessionsMap.end(); ++oClientSessionIterator)
	{
		if (oClientSessionIterator->second.GetClientAddress() == oClientSocketAddress)
			return oClientSessionIterator->second.GetSessionId();
	}

	return std::nullopt;
}

std::optional<int> SessionManager::CreateSession(const IN networking::SocketAddress& oClientSocketAddress)
{
	if(m_oClientSessionsMap.size() >= networking::n_MAX_PLAYER_SESSIONS_SUPPORTED)
	{
		LOG_WARN(SERVER_LOG_SERVER_FULL, m_oClientSessionsMap.size(), oClientSocketAddress.ToString());
		return std::nullopt;
	}

	const auto oExistingSessionId = FindByAddress(oClientSocketAddress);
	if (oExistingSessionId.has_value())
	{
		LOG_WARN(SERVER_LOG_CLIENT_ALREADY_CONNECTED, oClientSocketAddress.ToString());
		return oExistingSessionId.value();
	}

	Session oSession(m_nNextSessionId, oClientSocketAddress);
	m_oClientSessionsMap.try_emplace(m_nNextSessionId++, oSession);

	return oSession.GetSessionId();
}

const Session& SessionManager::GetSession(const IN int nSessionId) const
{
	return m_oClientSessionsMap.at(nSessionId);
}