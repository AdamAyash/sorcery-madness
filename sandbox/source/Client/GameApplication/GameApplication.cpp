#include "GameApplication.h"
#include "GameStates/ExampleGameState/ExampleBaseGameLayer.h"
#include "GameStates/ConnectingGameState/ConnectingGameStateLayer.h"
#include "../LogMessages/ClientLogMessages.h"

GameApplication::GameApplication()
{
}

GameApplication::~GameApplication()
{
}

bool GameApplication::Initialize()
{
	if (!BASE::Initialize())
	{
		LOG_DEBUG(CLIENT_LOG_ENGINE_INIT_FAILED);
		return false;
	}

	m_oGameContext = common::CreateScope<GameContext>();
	PushLayer(new ConnectingGameStateLayer(*m_oGameContext));

	return true;
}