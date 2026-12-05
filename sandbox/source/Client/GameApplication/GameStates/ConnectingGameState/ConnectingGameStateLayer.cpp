#include "ConnectingGameStateLayer.h"
#include "../../GameContext.h"

ConnectingGameStateLayer::ConnectingGameStateLayer(IN GameContext& oGameContext)
	: m_oGameContext(oGameContext)
{
}

ConnectingGameStateLayer::~ConnectingGameStateLayer()
{
}

void ConnectingGameStateLayer::OnEvent(engine::events::Event& oEvent)
{
}

void ConnectingGameStateLayer::OnUpdate(IN const engine::GameTime& oGameTime)
{
}

bool ConnectingGameStateLayer::Initialize()
{
	m_oGameContext.m_oNetworkManager.
}

bool ConnectingGameStateLayer::LoadContent()
{
}