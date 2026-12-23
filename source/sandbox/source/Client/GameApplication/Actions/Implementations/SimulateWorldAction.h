#pragma once

#include "../Base/ClientAction.h"
#include "../../GameContext.h"
#include <vector>
#include <GameShared/Player.h>

class SimulateWorldAction : public ClientAction
{
public:
	SimulateWorldAction(IN const std::vector<gameShared::Player> oPlayers);
	~SimulateWorldAction() = default;
	
public:
	bool Execute(IN GameContext& oGameContext) override;
	bool OnFailure(GameContext& oContext) override;

	ACTION_CATEGORY(Game)

private:
	const std::vector<gameShared::Player> m_oPlayers;
};