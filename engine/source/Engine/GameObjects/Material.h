#pragma once

#include <Common/Common.h>
#include "../Graphics/OpenGL/Shader.h"
#include <string>
#include <matrix.hpp>
#include "../Graphics/OpenGL/OpenGLObject.h"
#include "../Graphics/OpenGL/Texture2D.h"
#include "../ResourceManager/ResourceManager.h"

namespace engine
{
	class Material final : public OpenGLObject, public IResource
	{
	public:
		Material();
		~Material();

	public:
		void SetShaderProgram(IN const common::Reference<Shader> oShaderProgam);
		void SetTexture(IN const common::Reference<Texture2D> oTexture2D);

		void SetUniforms(IN const std::string& strName, IN const glm::mat4& oMatrix);

		void Generate() override;
		void Bind() const override;
		void UnBind() const override;
		void Destroy() override;

	private:
		common::Reference<Shader> m_pShaderProgram = nullptr;
		common::Reference<Texture2D> m_pTexture = nullptr;

		std::unordered_map<std::string, glm::mat4> m_oMatrixUniformsMap;
	};
}