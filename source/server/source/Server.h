#pragma once

#include <Common/Common.h>
#include "ServerContext/ServerContext.h"
#include "Networking/ServerNetworkManager.h"
#include "Sessions/SessionManager.h"
#include "Actions/ServerActionManager.h"

class Server final : public common::NonCopyableObject
{
public:
	Server();
	~Server();

public:
	void Run();

private:
	void Tick();
	void Simulate();

private:
	bool m_bIsRunning = false;

	common::Scope<SessionManager> m_oSessionManager = common::CreateScope<SessionManager>();
	common::Scope<ServerNetworkManager> m_oNetworkManager = nullptr;
	common::Scope<ServerContext> m_oServerContext = nullptr;

	ServerActionManager& m_oServerActionManager = ServerActionManager::GetInstance();
};
