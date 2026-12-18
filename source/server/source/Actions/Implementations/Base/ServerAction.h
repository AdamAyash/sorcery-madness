#pragma once

#include <Common/Actions/IAction.h>
#include "../../../ServerContext/ServerContext.h"

class ServerAction : public common::actions::IAction<ServerContext>
{
protected:
	ServerAction()
	{
	}

public:
	~ServerAction()
	{
	}
};