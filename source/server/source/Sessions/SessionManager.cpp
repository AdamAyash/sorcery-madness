#include "SessionManager.h"
#include "Session.h"
#include <Networking/NetworkingConfig.h>
#include "../LogMessages/ServerLogMessages.h"
#include <Common/Random/UUID.h>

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

	const auto nSessionId = common::UUID();

	Session oSession(nSessionId, oClientSocketAddress);
	m_oClientSessionsMap.try_emplace(nSessionId, oSession);

	return oSession.GetSessionId();
}

bool SessionManager::RemoveSession(const IN uint32_t nSessionId)
{
	if (!m_oClientSessionsMap.contains(nSessionId))
	{
		//TODO LOG
		return false;
	}

	m_oClientSessionsMap.erase(nSessionId);

	return true;
}

const Session& SessionManager::GetSession(const IN int nSessionId) const
{
	return m_oClientSessionsMap.at(nSessionId);
}