#pragma once

#include "OpenGLObject.h"
#include <string>
#include <GLFW/glfw3.h>
#include <matrix.hpp>
#include <unordered_map>
#include "../../ResourceManager/IResource.h"

namespace engine::graphics
{
	class Shader : public OpenGLObject, public IResource
	{
	public:
		Shader(IN const std::string& strShaderName, 
			   IN const std::string& strVertexShaderSourceFilePath,
			   IN const std::string& strFragmentShaderSourceFilePath);

		~Shader();

	public:
		virtual void Generate() override;
		virtual void Bind() const override;
		virtual void UnBind() const override;
		virtual void Destroy() override;

		bool IsShaderValid() const;

		void SetMatrix(IN const std::string& strName, IN const glm::mat4& oMatrix);

	private:
		const bool Create(IN const std::string& strVertexShaderSourceFilePath, IN const std::string& strFragmentShaderSourceFilePath);
		GLint GetUniformLocationFromCache(IN const std::string& strName);

	private:
		const std::string m_strShaderName;
		bool m_bIsShaderValid = false;

		std::unordered_map<std::string, GLuint> m_oUniformLocationsCache;
	};
};
