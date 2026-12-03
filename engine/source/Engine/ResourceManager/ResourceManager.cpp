#include "ResourceManager.h"
#include "../Graphics/OpenGL/Shader.h"
#include "../Graphics/OpenGL/Texture2D.h"
#include "../GameObjects/Material.h"
#include "stb_image.cpp"
#include "../Core/Application/Application.h"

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
		if (m_ResourcesMap.contains(strShaderName))
		{
			LOG_WARN("Shader: '{0}' has alrady been loaded", strShaderName);
			return true;
		}

		common::Reference<Shader> oShaderProgram = common::CreateReference<Shader>(strShaderName, strVertexShaderSourceFilePath, 
			strFragmentShaderSourceFilePath);

		if (!oShaderProgram->IsShaderValid())
			return false;

		m_ResourcesMap[strShaderName] = oShaderProgram;

		return true;
	}

	bool ResourceManager::LoadTexture2D(IN const std::string& strResourceName, IN const std::string& strTexturePath)
	{
		if (m_ResourcesMap.contains(strResourceName))
		{
			LOG_WARN("Texture: '{0}' has alrady been loaded", strResourceName);
			return true;
		}

		int nWidth = 0;
		int nHeight = 0;
		int nChannels = 0;

		const PBYTE const pTextureData = stbi_load(strTexturePath.c_str(), &nWidth, &nHeight, &nChannels, 0);
		if (!pTextureData)
		{
			LOG_ERROR("An error occured while loading texture: '{0}'", strTexturePath);
			return false;
		}

		common::Reference<Texture2D> pTexture2D = common::CreateReference<Texture2D>(nWidth, nHeight, pTextureData);

		m_ResourcesMap[strResourceName] = pTexture2D;

		return true;
	}

	bool ResourceManager::LoadMaterial(IN const std::string& strMaterialName,
		IN const std::string& strShaderName,
		IN const std::string& strTextureName)
	{
		if (m_ResourcesMap.contains(strMaterialName))
		{
			LOG_WARN("Material: '{0}' has alrady been loaded", strMaterialName);
			return true;
		}

		common::Reference<Shader> oShaderProgram = GetResource<Shader>(strShaderName);
		if (!oShaderProgram || !oShaderProgram->IsShaderValid())
		{
			//TODO LOG
			return false;
		}

		common::Reference<Texture2D> oTexture = GetResource<Texture2D>(strTextureName);
		if (!oTexture)
		{
			//TODO LOG
			return false;
		}

		common::Reference<Material> oMaterial = common::CreateReference<Material>();
		oMaterial->SetShaderProgram(oShaderProgram);
		oMaterial->SetTexture(oTexture);

		m_ResourcesMap[strMaterialName] = oMaterial;

		return true;
	}

	void ResourceManager::Clear()
	{
		m_ResourcesMap.clear();
	}
}