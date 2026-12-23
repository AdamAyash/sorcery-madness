#pragma once

#include <Networking/NetworkEndpoint.h>
#include <Networking/Socket/Socket.h>

enum class ConnectionStatuses
{
	Disconnected,
	Connecting,
	Connected
};

class NetworkManager final : public networking::NetworkEndpoint<networking::Socket>
{
public:
	NetworkManager(IN const std::string &strServerIpAddress, IN const std::string &strPort);
	virtual ~NetworkManager();

public:
	bool Start() override;
	bool ConnectToServer();
	void Update();

	ConnectionStatuses GetConnectionStatus() const;
	void SetConnectionStatus(const IN ConnectionStatuses eConnectionStatus);

private:
	bool ProcessPacket(const IN networking::ReceivedPacket& oReceivedPacket) override;
	void Disconnect();

private:
	bool m_bIsRunning = false;
	ConnectionStatuses m_eConnectionStatus = ConnectionStatuses::Disconnected;
};