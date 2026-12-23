#pragma once

#include <Common/Actions/IAction.h>
#include "../../ServerContext/ServerContext.h"

class CreatePlayerAction final : public common::actions::IAction<ServerContext>
{
public:
	CreatePlayerAction(uint32_t nSessionId);
	~CreatePlayerAction();

public:
	bool Execute(ServerContext& oContext) override;
	bool OnFailure(ServerContext& oContext) override;

	ACTION_CATEGORY(Game)

private:
	uint32_t m_nSessionId = 0;
};