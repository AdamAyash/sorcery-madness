#pragma once

#include <Networking/Socket/ServerSocket.h>
#include <Networking/NetworkEndpoint.h>
#include "../Actions/ServerActionManager.h"

class SessionManager;

class ServerNetworkManager final : public networking::NetworkEndpoint<networking::ServerSocket>
{
public:
	ServerNetworkManager(IN SessionManager& oSessionManager, IN const std::string& strServerIpAddress, IN const std::string& strPort);
	~ServerNetworkManager();

public:
	bool Start() override;
	void Update();

private:
	bool ProcessPacket(const IN networking::ReceivedPacket& oReceivedPacket) override;
	bool ProcessSystemPackets(const IN networking::ReceivedPacket& oReceivedPacket);
	bool ProcessGamePackets(const IN networking::ReceivedPacket& oReceivedPacket);

private:
	SessionManager& m_oSessionManager;
	ServerActionManager& m_oServerActionManager = ServerActionManager::GetInstance();
};