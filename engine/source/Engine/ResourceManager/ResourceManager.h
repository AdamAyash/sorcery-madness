#pragma once

#include "map"
#include <string>
#include <mutex>
#include <Common/Common.h>
#include "../Graphics/OpenGL/OpenGLObject.h"

namespace engine
{
	class Application;
	class Shader;

	class  ResourceManager final
	{
	private:
		ResourceManager();
		ResourceManager(IN ResourceManager& otherResourceManager) = delete;

	public:
		~ResourceManager();

	public:
		void operator = (const ResourceManager&) = delete;

	public:
		static ResourceManager& GetInstance();

		bool LoadShaderProgram(IN const std::string& strShaderName,
			IN const std::string& strVertexShaderSourceFilePath,
			IN const std::string& strFragmentShaderSourceFilePath);

		bool LoadTexture2D(IN const std::string& strResourceName, 
			IN const std::string& strTexturePath);

		bool LoadMaterial(IN const std::string& strMaterialName,
			IN const std::string& strShaderName,
			IN const std::string& strTextureName);

		template<typename TResource>
		common::Reference<TResource> GetResource(IN const std::string& strResourceName)
		{
			static_assert(std::is_convertible_v<TResource*, OpenGLObject*>, "TResource must publicly inherit from OpenGLObject");
			return std::dynamic_pointer_cast<TResource>(m_ResourcesMap[strResourceName]);
		}

	private:
		void Clear();

	private:
		std::map <std::string, common::Reference<OpenGLObject>> m_ResourcesMap;
		static std::mutex m_oMutex;

		friend Application;
	};

}