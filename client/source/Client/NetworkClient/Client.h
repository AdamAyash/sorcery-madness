#pragma once

#include <Networking/NetworkEndpoint.h>
#include <Networking/Socket/Socket.h>
#include <Networking/Packets/ReceivedPacket.h>
#include "ConnectionStatuses.h"

class Client final : public networking::NetworkEndpoint<networking::Socket>
{
public:
	Client(IN const std::string &strServerIpAddress, IN const std::string &strPort);
	virtual ~Client();

public:
	bool Start() override;
	void Update();

private:
	bool ProcessPacket(const networking::ReceivedPacket &oReceivedPacket) override;

private:
	bool m_bIsRunning = false;
	ConnectionStatuses m_eConnectionStatus = ConnectionStatuses::Disconnected;
	std::vector<networking::ReceivedPacket> m_oReceivedPackets;
};