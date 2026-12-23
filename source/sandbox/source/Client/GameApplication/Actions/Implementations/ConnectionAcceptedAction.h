#pragma once

#include "../Base/ClientAction.h"
#include "../../GameContext.h"

class ConnectionAccptedAction final: public ClientAction
{
public:
	ConnectionAccptedAction(IN const uint32_t nSessionId);
	~ConnectionAccptedAction() = default;

public:
	bool Execute(IN GameContext& oGameContext) override;
	bool OnFailure(GameContext& oContext) override;

	ACTION_CATEGORY(System)

private:
	 uint32_t m_nSessionId = 0;
};