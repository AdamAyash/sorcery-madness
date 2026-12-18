#pragma once

#include <Networking/Socket/ServerSocket.h>
#include <Networking/NetworkEndpoint.h>
#include "../Actions/ServerActionManager.h"

class SessionManager;

class NetworkManager final : public networking::NetworkEndpoint<networking::ServerSocket>
{
public:
	NetworkManager(SessionManager& oSessionManager, const std::string& strServerIpAddress, const std::string& strPort);
	~NetworkManager();

public:
	bool Start() override;
	void Update();

private:
	bool ProcessPacket(const IN networking::ReceivedPacket& oReceivedPacket) override;
	bool HandleConnections(const IN networking::ReceivedPacket& oReceivedPacket);

private:
	SessionManager& m_oSessionManager;
	ServerActionManager& oServerActionManager = ServerActionManager::GetInstance();
};