#pragma once

#include <Common/Common.h>
#include <Engine/Layers/BaseGameLayer.h>
#include <Engine/EventSystem/Event.h>
#include <Engine/Core/Application/GameTime.h>
#include "GameObjects/PlayerGameObject.h"
#include "../../GameContext.h"
#include <unordered_map>

class ExampleBaseGameLayer : public engine::BaseGameLayer<GameContext>
{
public:
	ExampleBaseGameLayer(IN GameContext& oGameContext);
	~ExampleBaseGameLayer();
	
public:
	void OnEvent(engine::events::Event& oEvent) override;
	 void OnUpdate(IN const engine::GameTime& oGameTime) override;
	 void Draw(IN engine::graphics::Renderer2D& oRenderer2D) override;

private:
	bool Initialize() override;
	bool LoadContent() override;

private:
	bool SyncPlayers();
	void ProcessInput(IN const engine::GameTime& oGameTime);

private:
	PlayerGameObject* m_pLocalPlayer = nullptr;
	std::unordered_map<uint32_t, PlayerGameObject*> m_oPlayerGameObjects;

	engine::graphics::Camera2D m_oCamera;
};