#include "ExampleBaseGameLayer.h"
#include <Engine/Graphics/OpenGL/OpenGLQuad.h>

ExampleBaseGameLayer::ExampleBaseGameLayer()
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

	if (m_oInputManagger.IsKeyPressed(GLFW_KEY_A))
	{
		m_oPlayer.oTransform.oPosition.x -= 10 * oGameTime.GetDeltaTime();

	}

	if (m_oInputManagger.IsKeyPressed(GLFW_KEY_D))
	{
		m_oPlayer.oTransform.oPosition.x += 10 * oGameTime.GetDeltaTime();
	}
}

bool ExampleBaseGameLayer::Initialize()
{
	return true;
}

bool ExampleBaseGameLayer::LoadContent()
{
	if (!m_oResourceManager.LoadShaderProgram("Main", "assets/shaders/VertexShader.glsl", "assets/shaders/FragmentShader.glsl"))
	{
		//TODO LOG
		return false;
	}

	if (!m_oResourceManager.LoadTexture2D("PlayerTexture", "assets/textures/Player.png"))
	{
		//TODO LOG
		return false;
	}

	if (!m_oResourceManager.LoadMaterial("Player", "Main", "PlayerTexture"))
	{
		//TODO LOG
		return false;
	}

	m_oPlayer.oTransform.oPosition = glm::vec3(100.0f, 100.0f, 0.0f);
	m_oPlayer.oTransform.oScale = glm::vec3(32.0f, 32.0f, 1.0f);

	AddGameObject<PlayerGameObject>(m_oPlayer);

	return true;
}