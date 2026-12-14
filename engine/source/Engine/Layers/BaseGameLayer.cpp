#include "BaseGameLayer.h"
#include "../LogMessages/EngineLogMessages.h"

namespace engine
{
	BaseGameLayer::BaseGameLayer()
	{}

	BaseGameLayer::~BaseGameLayer()
	{}

	bool BaseGameLayer::OnAttach()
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

	bool BaseGameLayer::OnDetach()
	{
		m_oGameObjects.clear();

		return true;
	}

	void BaseGameLayer::OnUpdate(IN const GameTime& oGameTime)
	{
		for (auto& gameObjectIterator : m_oGameObjects)
		{
			gameObjectIterator->OnUpdate(oGameTime);
		}
	}

	void BaseGameLayer::Draw(IN graphics::Renderer2D& oRenderer2D)
	{
		for (auto& gameObjectIterator : m_oGameObjects)
		{
			gameObjectIterator->Draw(oRenderer2D);
		}
	}
}