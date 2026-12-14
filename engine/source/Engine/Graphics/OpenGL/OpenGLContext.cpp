#include "OpenGLContext.h"
#include "glad/glad.h"
#include "GLFW/glfw3.h"
#include <Common/Common.h>
#include "../../LogMessages/EngineLogMessages.h"

namespace engine::graphics
{
	OpenGLContext::OpenGLContext()
	{}

	OpenGLContext::~OpenGLContext()
	{}

	const bool OpenGLContext::InitializeOpenGLContext()
	{
		const int nIsGLFWInitialized = glfwInit();
		if (!nIsGLFWInitialized)
		{
			const char* pDescription = nullptr;
			const int nErrorCode = glfwGetError(&pDescription);

			LOG_ERROR(ENGINE_LOG_GLFW_INIT_FAILED, nErrorCode, pDescription ? pDescription : "unknown");
			return false;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		return true;
	}

	const bool OpenGLContext::InitializeGlad()
	{
		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		{
			LOG_ERROR(ENGINE_LOG_GLAD_INIT_FAILED);
			return false;
		}

		if (!CheckIfClientSupportsOpenGLVersion4())
		{
			LOG_ERROR(ENGINE_LOG_UNSUPPORTED_OPENGL_VERSION,
				reinterpret_cast<const char*>(glGetString(GL_VERSION)));

			return false;
		}

		return true;
	}

	void OpenGLContext::DisplayOpenGLContextInfo()
	{
		LOG_INFO(ENGINE_LOG_OPENGL_VENDOR, reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
		LOG_INFO(ENGINE_LOG_OPENGL_RENDERER, reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
		LOG_INFO(ENGINE_LOG_OPENGL_VERSION, reinterpret_cast<const char*>(glGetString(GL_VERSION)));
		LOG_INFO(ENGINE_LOG_OPENGL_GLSL_VERSION, reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION)));
	}

	const bool OpenGLContext::CheckIfClientSupportsOpenGLVersion4() const
	{
		return GLVersion.major > 4 || (GLVersion.major == 4 && GLVersion.minor >= 4);
	}
}
