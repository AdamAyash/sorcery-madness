#pragma once

#include <Engine/GameObjects/GameObject.h>

class PlayerGameObject final : public engine::GameObject
{
public:
	PlayerGameObject();
	~PlayerGameObject();

public:
	bool Initialize() override;
	void Draw(IN engine::graphics::Renderer2D& oRenderer2D) override;

public:
	float dVelocity = 0.0;
};