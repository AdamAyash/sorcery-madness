#include "PlayerGameObject.h"
#include <Engine/ResourceManager/ResourceManager.h>

PlayerGameObject::PlayerGameObject()
{
}

PlayerGameObject::~PlayerGameObject()
{
}

bool PlayerGameObject::Initialize()
{
	m_pMaterial = m_oResourceManager.GetResource<engine::Material>("Player");

	if (!m_pMaterial)
	{
		//TODO LOG
		return false;
	}

	return true;
}

void PlayerGameObject::Draw(IN engine::Renderer2D& oRenderer2D)
{
	engine::RenderCommand oRenderCommand;
	oRenderCommand.oTransform = oTransform;
	oRenderCommand.pMaterial = m_pMaterial;

	oRenderer2D.Submit(oRenderCommand);
}