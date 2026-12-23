#include "ConnectingGameStateLayer.h"
#include "../../GameContext.h"
#include "../../../LogMessages/ClientLogMessages.h"
#include "../../Actions/ClientActionManager/ClientActionManager.h"
#include <Engine/EventSystem/EventDispatcher.h>
#include "../../Events/ChangeGameStateEvent.h"

ConnectingGameStateLayer::ConnectingGameStateLayer(IN GameContext& oGameContext)
	: BaseGameLayer(oGameContext)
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
	if(m_oContext.pNetworkManager->GetConnectionStatus() == ConnectionStatuses::Connected)
	{
		ChangeGameStateEvent oChangeGameStateEvent;
		engine::SUBMIT_EVENT(oChangeGameStateEvent);
		LOG_INFO(CLIENT_LOG_CONNECTED);
	}

	m_oContext.pNetworkManager->Update();
	ClientActionManager::GetInstance().Execute(m_oContext, common::actions::ActionCategory::System);
}

bool ConnectingGameStateLayer::Initialize()
{
	m_oContext.pNetworkManager = common::CreateScope<NetworkManager>("127.0.0.1", "3000");

	if(!m_oContext.pNetworkManager->Start())
		return false;

	if(!m_oContext.pNetworkManager->ConnectToServer())
		return false;

	return true;
}

bool ConnectingGameStateLayer::LoadContent()
{
	return true;
}