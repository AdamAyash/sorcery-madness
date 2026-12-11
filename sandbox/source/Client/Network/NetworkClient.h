#pragma once

#include <Networking/NetworkEndpoint.h>
#include <Networking/Socket/Socket.h>
#include <Networking/Packets/Packet.h>

enum class ConnectionStatuses
{
	Disconnected,
	Connecting,
	Connected
};

class NetworkClient final : public networking::NetworkEndpoint<networking::Socket>
{
public:
	NetworkClient(IN const std::string &strServerIpAddress, IN const std::string &strPort);
	virtual ~NetworkClient();

public:
	bool Start() override;
	bool ConnectToServer();
	void Update();

	ConnectionStatuses GetConnectionStatus() const;
	void SetConnectionStatus(const IN ConnectionStatuses eConnectionStatus);

private:
	bool ProcessPacket(const IN networking::ReceivedPacket& oReceivedPacket) override;

private:
	bool m_bIsRunning = false;
	ConnectionStatuses m_eConnectionStatus = ConnectionStatuses::Disconnected;
};