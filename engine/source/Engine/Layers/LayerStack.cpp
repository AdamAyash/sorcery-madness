#include "LayerStack.h"
#include "Base/ILayer.h"
#include "../LogMessages/EngineLogMessages.h"
#include <typeinfo>

namespace engine
{
	LayerStack::LayerStack()
	{
	}

	LayerStack::~LayerStack()
	{
		Clear();
	}

	bool LayerStack::PushLayer(IN ILayer *const oLayer)
	{
		if (!oLayer->OnAttach())
		{
			LOG_ERROR(ENGINE_LOG_LAYER_ATTACH_FAILED, typeid(*oLayer).name());
			return false;
		}

		m_oLayers.push_back(oLayer);

		return true;
	}

	void LayerStack::OnEvent(events::Event &oEvent)
	{
		for (size_t nIndex = m_oLayers.size(); nIndex > 0; nIndex--)
		{
			const auto pCurrentLayer = m_oLayers.at(nIndex - 1);
			if (!pCurrentLayer)
				continue;

			if (oEvent.bIsHandled)
				return;

			pCurrentLayer->OnEvent(oEvent);
		}
	}

	void LayerStack::OnUpdate(IN const GameTime& oGameTime)
	{
		for (size_t nIndex = m_oLayers.size(); nIndex > 0; nIndex--)
		{
			const auto pCurrentLayer = m_oLayers.at(nIndex - 1);
			if (!pCurrentLayer)
				continue;

			pCurrentLayer->OnUpdate(oGameTime);
		}
	}

	void LayerStack::Draw(IN Renderer2D &oRenderer2D)
	{
		for (size_t nIndex = m_oLayers.size(); nIndex > 0; nIndex--)
		{
			const auto pCurrentLayer = m_oLayers.at(nIndex - 1);
			if (!pCurrentLayer)
				continue;

			pCurrentLayer->Draw(oRenderer2D);
		}
	}

	void LayerStack::Clear()
	{
		for (size_t nIndex = m_oLayers.size(); nIndex > 0; nIndex--)
		{
			const auto pCurrentLayer = m_oLayers.at(nIndex - 1);
			if (!pCurrentLayer)
				continue;

			pCurrentLayer->OnDetach();

			delete pCurrentLayer;
		}

		m_oLayers.clear();
	}
}