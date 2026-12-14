#include "Material.h"
#include "../LogMessages/EngineLogMessages.h"

namespace engine
{
	Material::Material()
	{
	}

	Material::~Material()
	{
		Destroy();
	}

	void Material::SetShaderProgram(IN const common::Reference<Shader> oShaderProgam)
	{
		m_pShaderProgram = oShaderProgam;
	}

	void Material::SetTexture(IN const common::Reference<Texture2D> oTexture2D)
	{
		m_pTexture = oTexture2D;
	}

	void Material::SetUniforms(IN const std::string& strName, IN const glm::mat4& oMatrix)
	{
		m_oMatrixUniformsMap[strName] =  oMatrix;
	}

	void Material::Generate()
	{
	}

	void Material::Bind() const
	{
		if (!m_pShaderProgram)
		{
			LOG_ERROR_ONCE(ENGINE_LOG_MATERIAL_NO_SHADER);
			return;
		}

		if (!m_pTexture)
		{
			LOG_ERROR_ONCE(ENGINE_LOG_MATERIAL_NO_TEXTURE);
			return;
		}

		m_pTexture->Bind();
		m_pShaderProgram->Bind();

		for (const auto& oMatrixUniformsIterator : m_oMatrixUniformsMap)
			m_pShaderProgram->SetMatrix(oMatrixUniformsIterator.first, oMatrixUniformsIterator.second);
	}

	void Material::UnBind() const
	{
		if (!m_pShaderProgram)
		{
			LOG_ERROR_ONCE(ENGINE_LOG_MATERIAL_NO_SHADER);
			return;
		}

		m_pShaderProgram->UnBind();
	}

	void Material::Destroy()
	{
		m_oMatrixUniformsMap.clear();
	}
}