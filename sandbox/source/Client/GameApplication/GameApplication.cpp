#include "GameApplication.h"
#include "GameStates/ExampleGameState/ExampleBaseGameLayer.h"
#include "GameStates/ConnectingGameState/ConnectingGameStateLayer.h"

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
		//TODO ERROR.
		return false;
	}

	m_oGameContext = common::CreateScope<GameContext>();
	PushLayer(new ConnectingGameStateLayer(*m_oGameContext));

	return true;
}