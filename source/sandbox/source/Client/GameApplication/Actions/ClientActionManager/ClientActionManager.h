#pragma once

#include <Common/Common.h>
#include <Common/Actions/ActionQueue.h>
#include <Networking/Packets/ReceivedPacket.h>
#include <Networking/Packets/PacketFactory.h>
#include "../Base/ClientAction.h"
#include <vector>

class ClientActionManager final : public common::actions::ActionQueue<GameContext>
{
private:
	ClientActionManager() = default;
public:
	~ClientActionManager() = default;

public:
	static ClientActionManager& GetInstance();

	bool Submit(const IN networking::ReceivedPacket& oRecievedPacket);

private:
	common::Scope<ClientAction> ConstructAction(const IN networking::ReceivedPacket& oRecievedPacket);

private:
	networking::PacketFactory m_oPacketFactory;
};