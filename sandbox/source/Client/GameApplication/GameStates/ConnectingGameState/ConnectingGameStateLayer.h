
#pragma once

class ConnectingGameStateLayer : public engine::BaseGameLayer
{
public:
	ConnectingGameStateLayer();
	~ConnectingGameStateLayer();

public:
	void OnEvent(engine::events::Event& oEvent) override;
	void OnUpdate(IN const engine::GameTime& oGameTime) override;

private:
	bool Initialize() override;
	bool LoadContent() override;

private:
};