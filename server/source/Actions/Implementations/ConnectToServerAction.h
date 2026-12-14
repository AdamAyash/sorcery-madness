#pragma once

#include "../Base/ServerAction.h"
#include "../../ServerContext/ServerContext.h"

class ConnectToServerAction final : public ServerAction
{
public:
	ConnectToServerAction(const IN networking::SocketAddress& oClintAddress);
	~ConnectToServerAction();

public:
	bool Execute(IN ServerContext& oServerContext) override;
	ActionCategory GetActionCategory() const override;
};