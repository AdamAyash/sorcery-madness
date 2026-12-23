#pragma once

#include "Base/ILayer.h"
#include "../GameObjects/GameObject.h"
#include "../InputManager/InputManager.h"
#include "../ResourceManager/ResourceManager.h"
#include "../LogMessages/EngineLogMessages.h"
#include <typeinfo>

namespace engine
{
	template<class TContext>
	class BaseGameLayer : public ILayer
	{
	protected:
		BaseGameLayer(TContext& oContext)
			: m_oContext(oContext)
		{
		}

	public:
		virtual ~BaseGameLayer() = default;

	public:
		virtual bool OnAttach() override
		{
			if (!Initialize())
			{
				LOG_ERROR(ENGINE_LOG_LAYER_INIT_FAILED, typeid(*this).name());
				return false;
			}

			if (!LoadContent())
			{
				LOG_DEBUG(ENGINE_LOG_LAYER_LOAD_CONTENT_FAILED, typeid(*this).name());
				return false;
			}

			return true;
		}

		virtual bool OnDetach() override
		{
			m_oGameObjects.clear();

			return true;
		}

		virtual void OnUpdate(IN const GameTime& oGameTime) override
		{
			for (auto& gameObjectIterator : m_oGameObjects)
			{
				gameObjectIterator->OnUpdate(oGameTime);
			}
		}

		virtual void Draw(IN graphics::Renderer2D& oRenderer2D) override
		{
			for (auto& gameObjectIterator : m_oGameObjects)
			{
				gameObjectIterator->Draw(oRenderer2D);
			}
		}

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
		TContext& m_oContext;

		ResourceManager& m_oResourceManager = ResourceManager::GetInstance();
		InputManager& m_oInputManagger = InputManager::GetInstance();

	private:
		GameObjectsList m_oGameObjects;
	};
}