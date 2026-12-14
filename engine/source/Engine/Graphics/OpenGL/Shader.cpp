#include "Shader.h"
#include <Common/Common.h>
#include "../../FileSystem/FileSystem.h"
#include <gtc/type_ptr.hpp>
#include "../../LogMessages/EngineLogMessages.h"

#define SHADER_COMPILATION_INFO_BUFFER_SIZE 512

namespace engine::graphics
{
	Shader::Shader(IN const std::string& strShaderName, 
				   IN const std::string &strVertexShaderSourceFilePath,
				   IN const std::string &strFragmentShaderSourceFilePath)
		: m_strShaderName(strShaderName)
	{
		common::Timer oTimer;
		m_bIsShaderValid = Create(strVertexShaderSourceFilePath, strFragmentShaderSourceFilePath);
		if (!m_bIsShaderValid)
		{
			LOG_ERROR(ENGINE_LOG_SHADER_CREATE_FAILED, m_strShaderName);
		}
		else
		{
			LOG_INFO(ENGINE_LOG_SHADER_CREATED, m_strShaderName, oTimer.ElapsedMilliseconds());
		}
	}

	Shader::~Shader()
	{
		Destroy();
	}

	void Shader::Generate()
	{
	}

	void Shader::Bind() const
	{
		glUseProgram(m_nObjectID);
	}

	void Shader::UnBind() const
	{
	}

	void Shader::Destroy()
	{
		if (m_nObjectID != INVALID_OBJECT_ID)
			glDeleteProgram(m_nObjectID);
	}

	bool Shader::IsShaderValid() const
	{
		return m_bIsShaderValid;
	}

	void Shader::SetMatrix(IN const std::string &strName, IN const glm::mat4 &oMatrix)
	{
		const auto nUnifromLocation = GetUniformLocationFromCache(strName);
		glUniformMatrix4fv(nUnifromLocation, 1, false, glm::value_ptr(oMatrix));
	}

	const bool Shader::Create(IN const std::string &strVertexShaderSourceFilePath, IN const std::string &strFragmentShaderSourceFilePath)
	{
		const std::string strVertexShaderSource = FileSystem::ReadFileContents(strVertexShaderSourceFilePath);
		const char *const pVertexShaderSource = strVertexShaderSource.c_str();

		const std::string strFragmentShaderSource = FileSystem::ReadFileContents(strFragmentShaderSourceFilePath);
		const char *const pFragmentShaderSource = strFragmentShaderSource.c_str();

		GLint bIsSuccessful = FALSE;
		char shaderCompilationInfoBuffer[SHADER_COMPILATION_INFO_BUFFER_SIZE];

		const GLuint nVertexShaderProgram = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(nVertexShaderProgram, 1, &pVertexShaderSource, NULL);
		glCompileShader(nVertexShaderProgram);

		glGetShaderiv(nVertexShaderProgram, GL_COMPILE_STATUS, &bIsSuccessful);
		if (!bIsSuccessful)
		{
			glGetShaderInfoLog(nVertexShaderProgram, SHADER_COMPILATION_INFO_BUFFER_SIZE, NULL, shaderCompilationInfoBuffer);

			LOG_ERROR(ENGINE_LOG_SHADER_COMPILE_FAILED, m_strShaderName, "vertex", shaderCompilationInfoBuffer);
			glDeleteShader(nVertexShaderProgram);

			return false;
		}

		const GLuint nFragmentShaderProgram = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(nFragmentShaderProgram, 1, &pFragmentShaderSource, NULL);
		glCompileShader(nFragmentShaderProgram);

		glGetShaderiv(nFragmentShaderProgram, GL_COMPILE_STATUS, &bIsSuccessful);
		if (!bIsSuccessful)
		{
			glGetShaderInfoLog(nFragmentShaderProgram, SHADER_COMPILATION_INFO_BUFFER_SIZE, NULL, shaderCompilationInfoBuffer);

			LOG_ERROR(ENGINE_LOG_SHADER_COMPILE_FAILED, m_strShaderName, "fragment", shaderCompilationInfoBuffer);

			glDeleteShader(nVertexShaderProgram);
			glDeleteShader(nFragmentShaderProgram);

			return false;
		}

		m_nObjectID = glCreateProgram();
		glAttachShader(m_nObjectID, nVertexShaderProgram);
		glAttachShader(m_nObjectID, nFragmentShaderProgram);
		glLinkProgram(m_nObjectID);

		glGetProgramiv(m_nObjectID, GL_LINK_STATUS, &bIsSuccessful);
		if (!bIsSuccessful)
		{
			glGetProgramInfoLog(m_nObjectID, SHADER_COMPILATION_INFO_BUFFER_SIZE, NULL, shaderCompilationInfoBuffer);
			LOG_ERROR(ENGINE_LOG_SHADER_LINK_FAILED, m_strShaderName, shaderCompilationInfoBuffer);

			glDeleteShader(nVertexShaderProgram);
			glDeleteShader(nFragmentShaderProgram);

			glDeleteProgram(m_nObjectID);
			m_nObjectID = INVALID_OBJECT_ID;

			return false;
		}

		glDeleteShader(nVertexShaderProgram);
		glDeleteShader(nFragmentShaderProgram);

		return true;
	}

	GLint Shader::GetUniformLocationFromCache(IN const std::string& strName)
	{
		if (m_oUniformLocationsCache.contains(strName))
		{
			return m_oUniformLocationsCache[strName];
		}
		else
		{
			const auto nUniformLocation = glGetUniformLocation(m_nObjectID, strName.c_str());
			m_oUniformLocationsCache.emplace(strName, nUniformLocation);

			return nUniformLocation;
		}
	}

};
