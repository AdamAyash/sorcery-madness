#pragma once

#include "Base/ServerAction.h"

class MovePlayerAction : public ServerAction
{
public:
	MovePlayerAction(IN const uint32_t nSessionId, IN const float fMovePositionX, 
		IN const float fMovePositionY, IN const double dDeltaTime);
	~MovePlayerAction() = default;

public:
	bool Execute(ServerContext& oContext) override;
	bool OnFailure(ServerContext& oContext) override;

	ACTION_CATEGORY(Game)

private:
	uint32_t m_nSessionId = 0;

	float m_fMovePositionX = 0;
	float m_fMovePositionY = 0;
	double m_dDeltaTime = 0;

};