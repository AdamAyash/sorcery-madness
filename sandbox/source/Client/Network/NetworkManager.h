#pragma once

#include "Client.h"

class NetworkManager
{
public:
	NetworkManager();
	~NetworkManager();

private:
	Client m_oClient;
};