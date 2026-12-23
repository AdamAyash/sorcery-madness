#pragma once

#include "../../../GameApplication/GameContext.h"
#include <Common/Actions/IAction.h>

class ClientAction : public common::actions::IAction<GameContext>
{
protected:
	ClientAction()
	{
	}

public:
	virtual ~ClientAction()
	{
	}
};