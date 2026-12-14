#include "SimulateWorldAction.h"

SimulateWorldAction::SimulateWorldAction(IN const std::vector<gameShared::Player> oPlayers)
	: m_oPlayers(oPlayers)
{
}

bool SimulateWorldAction::Execute(IN GameContext& oGameContext)
{
    auto& oWorld = oGameContext.pGameWorld;

    for (const auto& oPlayer : m_oPlayers)
    {
        auto* pPlayer = oWorld.GetPlayer(oPlayer.GetId());

        if (!pPlayer)
            continue;

        pPlayer->SetPosition(oPlayer.GetPosition());
    }

	return true;
}