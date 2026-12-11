#include "FileSystem.h"
#include <Common//Common.h>
#include <fstream>
#include "../LogMessages/EngineLogMessages.h"

namespace engine
{
	const std::string FileSystem::ReadFileContents(const std::string& strFilePath)
	{
		std::string strFileContents;
		std::ifstream oInputStream(strFilePath, std::ios::in | std::ios::binary); // ifstream closes itself due to RAII
		if (oInputStream)
		{
			oInputStream.seekg(0, std::ios::end);
			const size_t nnFileSize = oInputStream.tellg();
			if (nnFileSize)
			{
				strFileContents.resize(nnFileSize);
				oInputStream.seekg(0, std::ios::beg);
				oInputStream.read(&strFileContents[0], nnFileSize);
			}
			else
			{
				LOG_ERROR(ENGINE_LOG_FILE_EMPTY, strFilePath);
			}
		}
		else
		{
			LOG_ERROR(ENGINE_LOG_FILE_OPEN_FAILED, strFilePath);
		}

		return strFileContents;
	}
}