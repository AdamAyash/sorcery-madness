#pragma once

#include "Base/ILayer.h"
#include "../GameObjects/GameObject.h"
#include "../InputManager/InputManager.h"
#include "../ResourceManager/ResourceManager.h"
#include "../LogMessages/EngineLogMessages.h"
#include <typeinfo>

namespace engine
{
	class BaseGameLayer : public ILayer
	{
	protected:
		BaseGameLayer();
	public:
		virtual ~BaseGameLayer();

	public:
		virtual bool OnAttach() override;
		virtual bool OnDetach() override;
		virtual void OnUpdate(IN const GameTime& oGameTime) override;
		virtual void Draw(IN graphics::Renderer2D& oRenderer2D) override;

	protected:
		template<class TGameObject>
		TGameObject* AddGameObject(IN common::Scope<TGameObject> pGameObject)
		{
			static_assert(std::is_convertible_v<TGameObject*, GameObject*>,
				"TGameObject must publicly inherit from GameObject");

			if (!pGameObject || !pGameObject->Initialize())
			{
				LOG_ERROR(ENGINE_LOG_GAME_OBJECT_INIT_FAILED, typeid(TGameObject).name());
				return nullptr;
			}

			TGameObject* pRawGameObject = pGameObject.get();
			m_oGameObjects.push_back(std::move(pGameObject));

			return pRawGameObject;
		}

	private:
		virtual bool Initialize() PURE;
		virtual bool LoadContent() PURE;

	protected:
		ResourceManager& m_oResourceManager = ResourceManager::GetInstance();
		InputManager& m_oInputManagger = InputManager::GetInstance();

	private:
		GameObjectsList m_oGameObjects;
	};
}