#pragma once

#include <Common/Common.h>
#include "../ServerContext/ServerWorld.h"

class ServerContext final : public common::NonCopyableObject
{
public:
	ServerContext() = default;
	~ServerContext() = default;

public:
	common::Scope<ServerWorld> oServerWorld = common::CreateScope<ServerWorld>();
};