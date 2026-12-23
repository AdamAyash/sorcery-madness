#include "Camera2D.h"
#include <gtc/matrix_transform.hpp>


namespace engine::graphics
{
	Camera2D::Camera2D()
	{
	}

	Camera2D::~Camera2D()
	{
	}

	void Camera2D::SetTarget(IN const glm::vec2& oTargetPosition)
	{
		m_oTargetPosition = oTargetPosition;
	}

	const glm::mat4 Camera2D::GetViewMatrix() const
	{
		return glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f),
			glm::vec3(0.0f, 0.0f, 0.0f),
			glm::vec3(0.0f, 1.0f, 0.0f));
	}
}