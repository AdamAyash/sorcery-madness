#include "ConnectionAcceptedAction.h"

ConnectionAccptedAction::ConnectionAccptedAction(IN const uint32_t nSessionId)
: m_nSessionId(nSessionId)
{

}

bool ConnectionAccptedAction::Execute(IN GameContext& oGameContext)
{
	oGameContext.pNetworkManager->SetConnectionStatus(ConnectionStatuses::Connected);
	oGameContext.nSessionId = m_nSessionId;

	return true;
}

bool ConnectionAccptedAction::OnFailure(GameContext& oContext)
{
	return true;
}