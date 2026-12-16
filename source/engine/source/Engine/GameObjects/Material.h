#pragma once

#include <Common/Common.h>
#include "../Graphics/OpenGL/Shader.h"
#include <string>
#include <matrix.hpp>
#include "../Graphics/OpenGL/Texture2D.h"
#include "../ResourceManager/ResourceManager.h"

namespace engine
{
	class Material final :  public IResource
	{
	public:
		Material();
		~Material();

	public:
		void SetShaderProgram(IN const common::Reference<graphics::Shader> oShaderProgam);
		void SetTexture(IN const common::Reference<graphics::Texture2D> oTexture2D);

		void SetUniforms(IN const std::string& strName, IN const glm::mat4& oMatrix);

		void Bind() const;
		void UnBind() const;
		void Destroy();

	private:
		common::Reference<graphics::Shader> m_pShaderProgram = nullptr;
		common::Reference<graphics::Texture2D> m_pTexture = nullptr;

		std::unordered_map<std::string, glm::mat4> m_oMatrixUniformsMap;
	};
}