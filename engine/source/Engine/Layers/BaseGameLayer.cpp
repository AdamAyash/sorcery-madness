#include "BaseGameLayer.h"
#include "../EventSystem/EventDispatcher.h"
#include "../LogMessages/EngineLogMessages.h"
#include <typeinfo>

namespace engine
{
	BaseGameLayer::BaseGameLayer()
	{
	}

	BaseGameLayer::~BaseGameLayer()
	{
	}

	bool BaseGameLayer::OnAttach()
	{
		Initialize();

		if (!LoadContent())
		{
			LOG_DEBUG(ENGINE_LOG_LAYER_LOAD_CONTENT_FAILED, typeid(*this).name());
			return false;
		}

		return true;
	}

	bool BaseGameLayer::OnDetach()
	{
		return true;
	}

	void BaseGameLayer::OnUpdate(IN const GameTime& oGameTime)
	{
		for (auto& gameObjectIterator : m_oGameObjects)
		{
			gameObjectIterator->OnUpdate(oGameTime);
		}
	}

	void BaseGameLayer::Draw(IN Renderer2D& oRenderer2D)
	{
		for (auto& gameObjectIterator : m_oGameObjects)
		{
			gameObjectIterator->Draw(oRenderer2D);
		}
	}
}