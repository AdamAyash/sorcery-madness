#pragma once

#include "OpenGLObject.h"
#include "../../ResourceManager/IResource.h"
#include <glm.hpp>

namespace engine::graphics
{
	class Texture2D : public OpenGLObject, public IResource
	{
	public:
		Texture2D(IN unsigned int nWidth, IN unsigned int nHeight, const PBYTE pTextureData);
		~Texture2D();

	public:
		virtual void Generate();
		virtual void Bind() const override;
		virtual void UnBind() const override;
		virtual void Destroy() override;

		unsigned int GetWidth() const;
		unsigned int GetHeight() const;
		glm::vec2 GetSize() const;

	private:
		unsigned int m_nWidth;
		unsigned int m_nHeight;

		const PBYTE m_pTextureData;
	};
}
