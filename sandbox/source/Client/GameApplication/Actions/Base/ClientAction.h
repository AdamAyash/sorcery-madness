#pragma once

#include "../../../GameApplication/GameContext.h"

class ClientAction
{
protected:
	ClientAction()
	{
	}

public:
	virtual ~ClientAction()
	{
	}

public:
	virtual bool Execute(IN GameContext& oGameContext) PURE;
};