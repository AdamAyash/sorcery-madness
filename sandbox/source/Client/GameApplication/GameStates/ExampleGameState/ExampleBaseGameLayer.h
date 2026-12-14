#pragma once

#include <Common/Common.h>
#include <Engine/Layers/BaseGameLayer.h>
#include <Engine/EventSystem/Event.h>
#include <Engine/Core/Application/GameTime.h>
#include "GameObjects/PlayerGameObject.h"
#include "../../GameContext.h"

class ExampleBaseGameLayer : public engine::BaseGameLayer
{
public:
	ExampleBaseGameLayer(IN GameContext& oGameContext);
	~ExampleBaseGameLayer();
	
public:
	void OnEvent(engine::events::Event& oEvent) override;
	 void OnUpdate(IN const engine::GameTime& oGameTime) override;

private:
	bool Initialize() override;
	bool LoadContent() override;

private:
	PlayerGameObject* m_pPlayer = nullptr;
	GameContext& m_oGameContext;
};