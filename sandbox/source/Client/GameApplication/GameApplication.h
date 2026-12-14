#pragma once

#include <Engine/Core/Application/Application.h>
#include "GameContext.h"
#include "Events/ChangeGameStateEvent.h"
#include "GameStates/ExampleGameState/ExampleBaseGameLayer.h"
#include "GameStates/ConnectingGameState/ConnectingGameStateLayer.h"

class GameApplication : public engine::Application
{
public:
	GameApplication();
	~GameApplication();

protected:
	bool Initialize() override;
	void OnEvent(IN engine::events::Event& oEvent) override;

private:
	bool OnChangeGameState(IN const ChangeGameStateEvent& oChangeGameStateEvent);

private:
	common::Scope<GameContext> m_oGameContext = nullptr;

	common::Reference<ExampleBaseGameLayer> m_oExampleBaseGameLayer = nullptr;
	common::Reference<ConnectingGameStateLayer> m_oConnectingGameStateLayer = nullptr;
};