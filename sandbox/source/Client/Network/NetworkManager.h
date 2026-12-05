#pragma once

#include "Client.h"

class NetworkManager
{
public:
	NetworkManager();
	~NetworkManager();

private:
	common::Scope<Client> m_oClient = nullptr;
};