#pragma once

#include <Common/Common.h>
#include "Transform.h"
#include "Material.h"
#include "../Graphics/Renderer2D/Renderer2D.h"
#include "../Core/Application/GameTime.h"
#include "../ResourceManager/ResourceManager.h"

namespace engine
{
	class GameObject : public common::NonCopyableObject
	{
	protected:
		GameObject();

	public:
		virtual ~GameObject();

	public:
		virtual bool Initialize() PURE;
		virtual void OnUpdate(IN const engine::GameTime& oGameTime);
		virtual void Draw(IN graphics::Renderer2D& oRenderer2D) PURE;

	public:
		Transform oTransform;

	protected:
		common::Reference<Material> m_pMaterial = nullptr;
		ResourceManager& m_oResourceManager = ResourceManager::GetInstance();

	private:

	};

	using GameObjectsList = std::vector<common::Scope<GameObject>>;
}