#pragma once

#include <Common/Common.h>
#include <optional>
#include <unordered_map>
#include <Networking/Socket/SocketAddress.h>

class Session;

class SessionManager final : public common::NonCopyableObject
{
public:
	SessionManager();

public:
	~SessionManager();

public:
	std::optional<int> FindByAddress(const IN networking::SocketAddress& oClientSocketAddress) const;
	std::optional<int> CreateSession(const IN networking::SocketAddress &oClientSocketAddress);

	bool RemoveSession(const IN uint32_t nSessionId);

	const Session& GetSession(const IN int nSessionId) const;

private:
	std::unordered_map<uint32_t, Session> m_oClientSessionsMap;
};