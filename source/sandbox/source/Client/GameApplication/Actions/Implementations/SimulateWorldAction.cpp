#include "SimulateWorldAction.h"

SimulateWorldAction::SimulateWorldAction(IN const std::vector<gameShared::Player> oPlayers)
	: m_oPlayers(oPlayers)
{
}

bool SimulateWorldAction::Execute(IN GameContext& oGameContext)
{
    auto& pGameWorld = oGameContext.pGameWorld;
	pGameWorld->SaveSnapshot(m_oPlayers);

	return true;
}

bool SimulateWorldAction::OnFailure(GameContext& oContext)
{
	return true;
}