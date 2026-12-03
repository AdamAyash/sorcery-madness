#pragma once

#include <Common/Common.h>
#include <Networking/Socket/ServerSocket.h>
#include <Networking/NetworkEndpoint.h>

class Server final : public networking::NetworkEndpoint<networking::ServerSocket>
{
public:
	Server(const std::string &strServerIpAddress, const std::string &strPort);
	~Server();

public:
	bool Start() override;
	void Run();

private:
	bool ProcessPacket(const networking::ReceivedPacket &oReceivedPacket) override;
	void Simulate();

private:
	bool m_bIsRunning = false;
};
