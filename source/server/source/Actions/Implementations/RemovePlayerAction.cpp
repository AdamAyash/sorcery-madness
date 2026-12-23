#include "RemovePlayerAction.h"

RemovePlayerAction::RemovePlayerAction(uint32_t nSessionId)
	: m_nSessionId(nSessionId)
{
}

RemovePlayerAction::~RemovePlayerAction()
{
}

bool RemovePlayerAction::Execute(ServerContext& oContext)
{
	if (!oContext.oServerWorld->RemovePlayer(m_nSessionId))
		return false;

	return true;
}

bool RemovePlayerAction::OnFailure(ServerContext& oContext)
{
	return true;
}