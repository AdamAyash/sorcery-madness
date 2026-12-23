#pragma once

#include <Common/Actions/IAction.h>
#include "../../ServerContext/ServerContext.h"

class RemovePlayerAction final : public common::actions::IAction<ServerContext>
{
public:
	RemovePlayerAction(uint32_t nSessionId);
	~RemovePlayerAction();

public:
	bool Execute(ServerContext& oContext) override;
	bool OnFailure(ServerContext& oContext) override;

	ACTION_CATEGORY(Game)

private:
	uint32_t m_nSessionId = 0;
};