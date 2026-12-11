#pragma once

#include <Networking/Socket/ServerSocket.h>
#include <Networking/NetworkEndpoint.h>
#include <Networking/Packets/Packet.h>

class NetworkManager final : public networking::NetworkEndpoint<networking::ServerSocket>
{
public:
	NetworkManager(const std::string& strServerIpAddress, const std::string& strPort);
	~NetworkManager();

public:
	bool Start() override;
	void Update();

private:
	bool ProcessPacket(const IN networking::ReceivedPacket& oReceivedPacket) override;
};