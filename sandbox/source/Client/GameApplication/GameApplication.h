#pragma once

#include <Engine/Core/Application/Application.h>
#include "GameContext.h"

class GameApplication : public engine::Application
{
public:
	GameApplication();
	~GameApplication();

protected:
	bool Initialize() override;

private:
	common::Scope<GameContext> m_oGameContext = nullptr;
};