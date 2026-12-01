#include "BaseGameLayer.h"
#include "../EventSystem/EventDispatcher.h"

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
			//TODO LOG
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