#pragma once

#include <Common/Common.h>

#include "../Networking/NetworkManager.h"
#include "../Sessions/SessionManager.h"
#include "../ServerContext/ServerWorld.h"

class ServerContext final : public common::NonCopyableObject
{
public:
	ServerContext(IN NetworkManager& oNetworkManager);
	~ServerContext() = default;

public:
	NetworkManager& oNetworkManager;
	common::Scope<ServerWorld> oServerWorld = common::CreateScope<ServerWorld>();
	common::Scope<SessionManager> oSessionManager = common::CreateScope<SessionManager>();
};