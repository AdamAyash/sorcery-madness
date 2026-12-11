#pragma once

#include <Common/Common.h>
#include "ServerContext/ServerContext.h"
#include "Networking/NetworkManager.h"
#include "Actions/ServerActionManager/ServerActionManager.h"

class Server final
{
public:
	Server();
	~Server();

public:
	void Run();

private:
	bool ProcessActions();
	void Simulate();

private:
	bool m_bIsRunning = false;
	common::Scope<NetworkManager> m_oNetworkManager = nullptr;
	common::Scope<ServerContext> m_oServerContext = nullptr;
	ServerActionManager& m_oServerActionManager = ServerActionManager::GetInstance();
};
