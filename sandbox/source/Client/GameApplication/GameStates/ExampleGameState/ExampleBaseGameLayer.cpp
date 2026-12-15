#include "ExampleBaseGameLayer.h"
#include "../../../LogMessages/ClientLogMessages.h"
#include "../../Actions/ClientActionManager/ClientActionManager.h"

ExampleBaseGameLayer::ExampleBaseGameLayer(IN GameContext& oGameContext)
	: m_oGameContext(oGameContext)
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

	m_oGameContext.pNetworkClient->Update();
	ClientActionManager::GetInstance().Execute(m_oGameContext);

	SyncPlayers();

	if (m_oInputManagger.IsKeyPressed(GLFW_KEY_A))
	{
		//m_pPlayer->oTransform.oPosition.x -= m_pPlayer->dVelocity * oGameTime.GetDeltaTime();

	}

	if (m_oInputManagger.IsKeyPressed(GLFW_KEY_D))
	{
		//m_pPlayer->oTransform.oPosition.x += m_pPlayer->dVelocity * oGameTime.GetDeltaTime();
	}
}

bool ExampleBaseGameLayer::Initialize()
{
	if (m_oGameContext.nSessionId == 0)
	{
		//TODO LOG
		return false;
	}

	m_oGameContext.pGameWorld = common::CreateScope<GameWorld>();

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
	const auto& oPlayers = m_oGameContext.pGameWorld->GetPlayers();
	for (const auto& oPlayer : oPlayers)
	{
		auto oCurrentPlayer = m_oPlayerGameObjects.find(oPlayer.first);

		PlayerGameObject* pPlayerGameObject = nullptr;

		if (oCurrentPlayer == m_oPlayerGameObjects.end())
		{
			pPlayerGameObject = AddGameObject(common::CreateScope<PlayerGameObject>());
			if (!pPlayerGameObject)
				return false;

			//TODO
			pPlayerGameObject->oTransform.oScale = glm::vec3(32, 32, 0);


			m_oPlayerGameObjects[oPlayer.first] = pPlayerGameObject;
		}
		else
		{
			pPlayerGameObject = m_oPlayerGameObjects[oPlayer.first];
		}

		pPlayerGameObject->oTransform.oPosition.x = oPlayer.second.fPositionX;
		pPlayerGameObject->oTransform.oPosition.y = oPlayer.second.fPositionY;

	}

	return true;
}