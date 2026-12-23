#include "ExampleBaseGameLayer.h"
#include "../../../LogMessages/ClientLogMessages.h"
#include "../../Actions/ClientActionManager/ClientActionManager.h"
#include <Networking/Packets/Impementations/MovePlayerPacket.h>

ExampleBaseGameLayer::ExampleBaseGameLayer(IN GameContext& oGameContext)
	: BaseGameLayer(oGameContext)
{
}

ExampleBaseGameLayer::~ExampleBaseGameLayer()
{
}

void ExampleBaseGameLayer::OnEvent(engine::events::Event& oEvent)
{
}

void ExampleBaseGameLayer::OnUpdate(IN const engine::GameTime& oGameTime)
{
	BASE::OnUpdate(oGameTime);

	m_oContext.pNetworkManager->Update();
	ClientActionManager::GetInstance().Execute(m_oContext, common::actions::ActionCategory::Game);

	SyncPlayers();
	ProcessInput(oGameTime);
	m_oCamera.SetTarget(m_pLocalPlayer->oTransform.oPosition);
}

void ExampleBaseGameLayer::Draw(IN engine::graphics::Renderer2D& oRenderer2D)
{
	oRenderer2D.BeginScene(&m_oCamera);
	BASE::Draw(oRenderer2D);
	oRenderer2D.EndScene();
}

bool ExampleBaseGameLayer::Initialize()
{
	if (m_oContext.nSessionId == 0)
	{
		//TODO LOG
		return false;
	}

	return true;
}

bool ExampleBaseGameLayer::LoadContent()
{
	if (!m_oResourceManager.LoadShaderProgram("Main", "assets/shaders/VertexShader.glsl", "assets/shaders/FragmentShader.glsl"))
	{
		LOG_DEBUG(CLIENT_LOG_RESOURCE_LOAD_FAILED, "Shader", "Main");
		return false;
	}

	if (!m_oResourceManager.LoadTexture2D("PlayerTexture", "assets/textures/Player.png"))
	{
		LOG_DEBUG(CLIENT_LOG_RESOURCE_LOAD_FAILED, "Texture", "PlayerTexture");
		return false;
	}

	if (!m_oResourceManager.LoadMaterial("Player", "Main", "PlayerTexture"))
	{
		LOG_DEBUG(CLIENT_LOG_RESOURCE_LOAD_FAILED, "Material", "Player");
		return false;
	}

	return true;
}

bool ExampleBaseGameLayer::SyncPlayers()
{
	const auto& oPlayers = m_oContext.pGameWorld->GetPlayers();
	for (const auto& oPlayerIterator : oPlayers)
	{
		auto oCurrentPlayer = m_oPlayerGameObjects.find(oPlayerIterator.first);

		PlayerGameObject* pPlayerGameObject = nullptr;

		if (oCurrentPlayer == m_oPlayerGameObjects.end())
		{
			pPlayerGameObject = AddGameObject(common::CreateScope<PlayerGameObject>());
			if (!pPlayerGameObject)
				return false;

			m_oPlayerGameObjects[oPlayerIterator.first] = pPlayerGameObject;
		}
		else
		{
			pPlayerGameObject = m_oPlayerGameObjects[oPlayerIterator.first];
		}

		pPlayerGameObject->oTransform.oPosition.x = oPlayerIterator.second.fPositionX;
		pPlayerGameObject->oTransform.oPosition.y = oPlayerIterator.second.fPositionY;
		pPlayerGameObject->dVelocity = oPlayerIterator.second.fVelocity;

		if (!m_pLocalPlayer)
		{
			if (m_oContext.nSessionId == oPlayerIterator.first)
				m_pLocalPlayer = pPlayerGameObject;
		}
	}

	return true;
}

void ExampleBaseGameLayer::ProcessInput(IN const engine::GameTime& oGameTime)
{
	if (m_oInputManagger.IsKeyPressed(GLFW_KEY_A))
	{
		m_pLocalPlayer->oTransform.oPosition.x -= m_pLocalPlayer->dVelocity * oGameTime.GetDeltaTime();

		networking::MovePlayerPacket oMovePlayerPacket;
		oMovePlayerPacket.nSessionId = m_oContext.nSessionId;
		oMovePlayerPacket.fMovePositionX = -1;
		oMovePlayerPacket.dDeltaTime = oGameTime.GetDeltaTime();

		if (!m_oContext.pNetworkManager->SendPacket(oMovePlayerPacket))
		{
		}
	}

	if (m_oInputManagger.IsKeyPressed(GLFW_KEY_D))
	{
		m_pLocalPlayer->oTransform.oPosition.x += m_pLocalPlayer->dVelocity * oGameTime.GetDeltaTime();

		networking::MovePlayerPacket oMovePlayerPacket;
		oMovePlayerPacket.nSessionId = m_oContext.nSessionId;
		oMovePlayerPacket.fMovePositionX = 1;
		oMovePlayerPacket.dDeltaTime = oGameTime.GetDeltaTime();

		if (!m_oContext.pNetworkManager->SendPacket(oMovePlayerPacket))
		{
		}
	}
}