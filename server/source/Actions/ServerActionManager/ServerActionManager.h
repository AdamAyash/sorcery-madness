#pragma once

#include <Common/Common.h>
#include <Networking/Packets/ReceivedPacket.h>
#include <Networking/Packets/PacketFactory.h>
#include "../../Actions/Base/ServerAction.h" 
#include "../../ServerContext/ServerContext.h"
#include "../Base/ActionCategory.h"
#include <vector>

class ServerActionManager final : public common::NonCopyableObject
{
private:
	ServerActionManager();
public:
	~ServerActionManager() = default;

public:
	static ServerActionManager& GetInstance();

	bool Submit(const IN networking::ReceivedPacket& oRecievedPacket);
	bool Execute(IN ServerContext& oServerContext, OPTIONAL ActionCategory eActionCatergory = ActionCategory::Undefined);

private:
	common::Scope<ServerAction> ConstructAction(const IN networking::ReceivedPacket& oRecievedPacket);

private:
	networking::PacketFactory m_oPacketFactory;
	std::vector<common::Scope<ServerAction>> m_oActionQueue;
};