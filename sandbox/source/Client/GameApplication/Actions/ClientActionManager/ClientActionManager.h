#pragma once

#include <Common/Common.h>
#include <Networking/Packets/ReceivedPacket.h>
#include <Networking/Packets/PacketFactory.h>
#include "../Base/ClientAction.h"
#include <vector>

class ClientActionManager final : public common::NonCopyableObject
{
private:
	ClientActionManager() = default;
public:
	~ClientActionManager() = default;

public:
	static ClientActionManager& GetInstance();

	bool Submit(const IN networking::ReceivedPacket& oRecievedPacket);
	bool Execute(IN GameContext& oGameContext);

private:
	common::Scope<ClientAction> ConstructAction(const IN networking::ReceivedPacket& oRecievedPacket);

private:
	networking::PacketFactory m_oPacketFactory;
	std::vector<common::Scope<ClientAction>> m_oActionQueue;
};