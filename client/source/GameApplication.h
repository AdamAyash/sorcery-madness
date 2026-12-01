#pragma once

#include <Engine/Core/Application/Application.h>
#include "Client/Client.h"

class GameApplication : public engine::Application
{
public:
	GameApplication();
	~GameApplication();

protected:
	bool Initialize() override;

private:
	Client m_oClient;
};