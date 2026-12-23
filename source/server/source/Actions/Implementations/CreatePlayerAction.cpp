#include "CreatePlayerAction.h"

CreatePlayerAction::CreatePlayerAction(uint32_t nSessionId)
	: m_nSessionId(nSessionId)
{
}

CreatePlayerAction::~CreatePlayerAction()
{
}

bool CreatePlayerAction::Execute(ServerContext& oContext)
{
	if (!oContext.oServerWorld->AddPlayer(m_nSessionId))
		return false;

	return true;
}

bool CreatePlayerAction::OnFailure(ServerContext& oContext)
{
	return true;
}