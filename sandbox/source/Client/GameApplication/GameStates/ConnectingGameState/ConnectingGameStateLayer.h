
#pragma once

#include <Engine/Layers/BaseGameLayer.h>

class GameContext;

class ConnectingGameStateLayer : public engine::BaseGameLayer
{
public:
	ConnectingGameStateLayer(IN GameContext& oGameContext);
	~ConnectingGameStateLayer();

public:
	void OnEvent(engine::events::Event& oEvent) override;
	void OnUpdate(IN const engine::GameTime& oGameTime) override;

private:
	bool Initialize() override;
	bool LoadContent() override;

private:
	GameContext& m_oGameContext;
};