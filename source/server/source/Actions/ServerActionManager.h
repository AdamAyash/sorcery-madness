#pragma once

#include <Common/Actions/ActionQueue.h>
#include "../ServerContext/ServerContext.h"
#include <Networking//Packets/ReceivedPacket.h>
#include "Implementations/Base/ServerAction.h"
#include <Common/Common.h>
#include <Networking/Packets/PacketFactory.h>

class ServerActionManager : public common::actions::ActionQueue<ServerContext>
{
public:
	ServerActionManager() = default;
	~ServerActionManager() = default;

public:
	static ServerActionManager& GetInstance();

	bool Sumbit(const IN networking::ReceivedPacket& oRecievedPacket);

private:
	common::Scope<ServerAction> ConstructAction(const IN networking::ReceivedPacket& oRecievedPacket);

private:
	networking::PacketFactory m_oPacketFactory;
};