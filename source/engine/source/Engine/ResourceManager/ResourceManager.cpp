#include "ResourceManager.h"
#include "../Graphics/OpenGL/Shader.h"
#include "../Graphics/OpenGL/Texture2D.h"
#include "../GameObjects/Material.h"
#include "stb_image.cpp"
#include "../Core/Application/Application.h"
#include "../LogMessages/EngineLogMessages.h"

namespace engine
{
	ResourceManager::ResourceManager()
	{
		stbi_set_flip_vertically_on_load(true);
	}

	ResourceManager::~ResourceManager()
	{
		Clear();
	}

	ResourceManager& ResourceManager::GetInstance()
	{
		static ResourceManager oResourceManager;
		return oResourceManager;
	}

	bool ResourceManager::LoadShaderProgram(IN const std::string& strShaderName,
		IN const std::string& strVertexShaderSourceFilePath,
		IN const std::string& strFragmentShaderSourceFilePath)
	{
		if (m_oResourcesMap.contains(strShaderName))
		{
			LOG_WARN(ENGINE_LOG_RESOURCE_ALREADY_LOADED, "Shader", strShaderName);
			return true;
		}

		common::Reference<graphics::Shader> oShaderProgram = common::CreateReference<graphics::Shader>(strShaderName, strVertexShaderSourceFilePath,
			strFragmentShaderSourceFilePath);

		if (!oShaderProgram->IsShaderValid())
			return false;

		m_oResourcesMap[strShaderName] = oShaderProgram;

		return true;
	}

	bool ResourceManager::LoadTexture2D(IN const std::string& strResourceName, IN const std::string& strTexturePath)
	{
		if (m_oResourcesMap.contains(strResourceName))
		{
			LOG_WARN(ENGINE_LOG_RESOURCE_ALREADY_LOADED, "Texture", strResourceName);
			return true;
		}

		int nWidth = 0;
		int nHeight = 0;
		int nChannels = 0;

		const PBYTE const pTextureData = stbi_load(strTexturePath.c_str(), &nWidth, &nHeight, &nChannels, STBI_rgb_alpha);
		if (!pTextureData)
		{
			LOG_ERROR(ENGINE_LOG_TEXTURE_LOAD_FAILED, strResourceName, strTexturePath, stbi_failure_reason());
			return false;
		}

		common::Reference<graphics::Texture2D> pTexture2D = common::CreateReference<graphics::Texture2D>(nWidth, nHeight, pTextureData);

		m_oResourcesMap[strResourceName] = pTexture2D;

		return true;
	}

	bool ResourceManager::LoadMaterial(IN const std::string& strMaterialName,
		IN const std::string& strShaderName,
		IN const std::string& strTextureName)
	{
		if (m_oResourcesMap.contains(strMaterialName))
		{
			LOG_WARN(ENGINE_LOG_RESOURCE_ALREADY_LOADED, "Material", strMaterialName);
			return true;
		}

		common::Reference<graphics::Shader> oShaderProgram = GetResource<graphics::Shader>(strShaderName);
		if (!oShaderProgram || !oShaderProgram->IsShaderValid())
		{
			LOG_ERROR(ENGINE_LOG_MATERIAL_SHADER_MISSING, strMaterialName, strShaderName);
			return false;
		}

		common::Reference<graphics::Texture2D> oTexture = GetResource<graphics::Texture2D>(strTextureName);
		if (!oTexture)
		{
			LOG_ERROR(ENGINE_LOG_MATERIAL_TEXTURE_MISSING, strMaterialName, strTextureName);
			return false;
		}

		common::Reference<Material> oMaterial = common::CreateReference<Material>();
		oMaterial->SetShaderProgram(oShaderProgram);
		oMaterial->SetTexture(oTexture);

		m_oResourcesMap[strMaterialName] = oMaterial;

		return true;
	}

	void ResourceManager::Clear()
	{
		m_oResourcesMap.clear();
	}
}