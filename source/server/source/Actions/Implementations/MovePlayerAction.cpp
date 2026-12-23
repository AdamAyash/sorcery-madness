#include "MovePlayerAction.h"


MovePlayerAction::MovePlayerAction(IN const uint32_t nSessionId,
	IN const float fMovePositionX, IN const float fMovePositionY, IN const double dDeltaTime)
	: m_nSessionId(nSessionId)
	, m_fMovePositionX(fMovePositionX),
	m_fMovePositionY(fMovePositionY),
	m_dDeltaTime (dDeltaTime)
{
}

bool MovePlayerAction::Execute(ServerContext& oContext)
{
	auto& oPlayers = oContext.oServerWorld->GetPlayer(m_nSessionId);
	oPlayers.fPositionX += oPlayers.fVelocity * m_dDeltaTime * m_fMovePositionX;

	return true;
}

bool MovePlayerAction::OnFailure(ServerContext& oContext)
{
	return true;
}
