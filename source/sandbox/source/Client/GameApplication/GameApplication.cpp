#include "GameApplication.h"
#include "../LogMessages/ClientLogMessages.h"
#include <Engine/EventSystem/EventDispatcher.h>
#include "Events/ChangeGameStateEvent.h"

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

	m_oConnectingGameStateLayer = common::CreateReference<ConnectingGameStateLayer>(*m_oGameContext);
	PushLayer(m_oConnectingGameStateLayer.get());

	return true;
}

void GameApplication::OnEvent(IN engine::events::Event& oEvent)
{
	BASE::OnEvent(oEvent);

	engine::events::EventDispatcher oEventDispatcher(oEvent);
	oEventDispatcher.Dispatch<ChangeGameStateEvent>(BIND_EVENT(GameApplication::OnChangeGameState));
}

bool GameApplication::OnChangeGameState(IN const ChangeGameStateEvent& oChangeGameStateEvent)
{
	PopLayer(m_oConnectingGameStateLayer.get());

	m_oExampleBaseGameLayer = common::CreateReference<ExampleBaseGameLayer>(*m_oGameContext);
	PushLayer(m_oExampleBaseGameLayer.get());

	return true;
}