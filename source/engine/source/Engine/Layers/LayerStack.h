#pragma once

#include <Common/Common.h>
#include <vector>
#include "../Graphics/Renderer2D/Renderer2D.h"
#include "../EventSystem/Event.h"
#include "../Core/Application/GameTime.h"

namespace engine
{
	class ILayer;

	class LayerStack final : public common::NonCopyableObject
	{
	public:
		LayerStack();
		~LayerStack();

	public:
		bool PushLayer(IN ILayer* const pLayer);
		void PopLayer(IN ILayer* pLayer);

		void OnEvent(events::Event& oEvent);
		void OnUpdate(IN const GameTime& oGameTime);
		void Draw(IN graphics::Renderer2D& oRenderer2D);

		void Clear();

	private:
		std::vector<ILayer*> m_oLayers;
	};
}