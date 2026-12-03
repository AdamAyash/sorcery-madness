#pragma once

#include "../Network/NetworkManager.h"
	 
class GameContext
{
public:
	GameContext();
	~GameContext();

private:
	NetworkManager m_oNetworkManager;
};