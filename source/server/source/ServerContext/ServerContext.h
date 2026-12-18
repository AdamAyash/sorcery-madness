#pragma once

#include <Common/Common.h>
#include "../Sessions/SessionManager.h"
#include "../ServerContext/ServerWorld.h"

class ServerContext final : public common::NonCopyableObject
{
public:
	ServerContext() = default;
	~ServerContext() = default;

public:
	common::Scope<SessionManager> m_oSessionManager = common::CreateScope<SessionManager>();
	common::Scope<ServerWorld> oServerWorld = common::CreateScope<ServerWorld>();
};