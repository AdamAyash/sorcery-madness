#include "ConnectingGameStateLayer.h"
#include "../../GameContext.h"
#include "../../../LogMessages/ClientLogMessages.h"
#include "../../Actions/ClientActionManager/ClientActionManager.h"
#include <Engine/EventSystem/EventDispatcher.h>
#include "../../Events/ChangeGameStateEvent.h"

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
	if(m_oGameContext.pNetworkManager->GetConnectionStatus() == ConnectionStatuses::Connected)
	{
		ChangeGameStateEvent oChangeGameStateEvent;
		engine::SUBMIT_EVENT(oChangeGameStateEvent);
		LOG_INFO(CLIENT_LOG_CONNECTED);
	}

	m_oGameContext.pNetworkManager->Update();
	ClientActionManager::GetInstance().Execute(m_oGameContext);
}

bool ConnectingGameStateLayer::Initialize()
{
	m_oGameContext.pNetworkManager = common::CreateScope<NetworkManager>("127.0.0.1", "3000");

	if(!m_oGameContext.pNetworkManager->Start())
		return false;

	if(!m_oGameContext.pNetworkManager->ConnectToServer())
		return false;

	return true;
}

bool ConnectingGameStateLayer::LoadContent()
{
	return true;
}