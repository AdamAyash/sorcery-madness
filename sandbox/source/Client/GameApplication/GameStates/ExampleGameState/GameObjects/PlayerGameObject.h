#pragma once

#include <Engine/GameObjects/GameObject.h>

class PlayerGameObject final : public engine::GameObject
{
public:
	PlayerGameObject();
	~PlayerGameObject();

public:
	bool Initialize() override;
	void Draw(IN engine::Renderer2D& oRenderer2D) override;

public:
	const double dVelocity = 15.5;
};