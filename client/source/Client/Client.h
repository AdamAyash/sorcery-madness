#pragma once

#include <Networking/NetworkEndpoint.h>
#include <Networking/Socket/Socket.h>
#include "ClientPacketProcessor/ClientPacketProcessor.h"
#include <Networking/Packets/ReceivedPacket.h>

class Client final : public networking::NetworkEndpoint<networking::Socket>
{
public:
	Client(IN const std::string &strServerIpAddress, IN const std::string &strPort);
	virtual ~Client();

public:
	bool Start() override;
	bool Connect();
	void Update();

private:
	bool ProcessPacket(const networking::ReceivedPacket &oReceivedPacket) override;

private:
	bool m_bIsRunning = false;
	ClientConnectionStatuses m_eClientConnectionStatus = ClientConnectionStatuses::Disconnected;
	//common::Scope<ClientPacketProcessor> m_oClientPacketProcessor;
	std::vector<networking::ReceivedPacket> m_oReceivedPackets;
};