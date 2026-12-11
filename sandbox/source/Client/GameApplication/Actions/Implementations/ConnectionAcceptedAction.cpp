#include "ConnectionAcceptedAction.h"

ConnectionAccptedAction::ConnectionAccptedAction(IN const uint32_t nSessionId)
: m_nSessionId(nSessionId)
{

}

bool ConnectionAccptedAction::Execute(IN GameContext& oGameContext)
{
	oGameContext.pNetworkClient->SetConnectionStatus(ConnectionStatuses::Connected);

	return true;
}