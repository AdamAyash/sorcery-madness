#pragma once

#include <Common/Common.h>
#include <glm.hpp>
#include "../GraphicsContext.h"

namespace engine::graphics
{
	class Camera2D final : public common::NonCopyableObject
	{
	public:
		Camera2D();
		~Camera2D();

	public:
		void SetTarget(IN const glm::vec2& oTargetPosition);
		const glm::mat4 GetViewMatrix() const;

	private:
		glm::vec2 m_oTargetPosition = glm::vec2();
		GraphicsContext& m_oGraphicsContext = GraphicsContext::GetInstance();
	};
}