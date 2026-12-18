#pragma once

#include <Common/Actions/ActionQueue.h>
#include "../ServerContext/ServerContext.h"

class ServerActionManager : public common::actions::ActionQueue<ServerContext>
{
public:
	ServerActionManager() = default;
	~ServerActionManager() = default;

public:
	static ServerActionManager& GetInstance();
};