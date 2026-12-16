#pragma once

#include <Common/Common.h>
#include "../../Graphics/Renderer2D/Renderer2D.h"
#include "../../EventSystem/IEventListener.h"
#include "../../Core/Application/GameTime.h"

namespace engine
{
	class ILayer : public events::IEventListener
	{
	protected:
		ILayer()
		{
		}
	
	public:
		virtual ~ILayer()
		{
		}

	public:
		virtual bool OnAttach() PURE;
		virtual void OnUpdate(IN const GameTime& oGameTime) PURE;
		virtual void Draw(IN graphics::Renderer2D& oRenderer2D) PURE;
		virtual bool OnDetach() PURE;
	};
}