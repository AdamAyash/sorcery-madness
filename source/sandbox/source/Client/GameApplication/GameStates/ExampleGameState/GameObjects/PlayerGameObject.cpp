#include "PlayerGameObject.h"
#include <Engine/ResourceManager/ResourceManager.h>
#include "../../../../LogMessages/ClientLogMessages.h"

PlayerGameObject::PlayerGameObject()
{
	oTransform.oScale = glm::vec3(64, 64, 0);
}

PlayerGameObject::~PlayerGameObject()
{
}

bool PlayerGameObject::Initialize()
{
	m_pMaterial = m_oResourceManager.GetResource<engine::Material>("Player");

	if (!m_pMaterial)
	{
		LOG_ERROR(CLIENT_LOG_MATERIAL_NOT_FOUND, "Player");
		return false;
	}

	return true;
}

void PlayerGameObject::Draw(IN engine::graphics::Renderer2D& oRenderer2D)
{
	engine::graphics::RenderCommand oRenderCommand;
	oRenderCommand.oTransform = oTransform;
	oRenderCommand.pMaterial = m_pMaterial;

	oRenderer2D.Submit(oRenderCommand);
}