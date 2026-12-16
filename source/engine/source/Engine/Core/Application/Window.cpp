#include "Window.h"
#include "../../Graphics/OpenGL/OpenGLContext.h"
#include "../../EventSystem/Events/WindowEvents/WindowCloseEvent.h"
#include "../../EventSystem/Events/WindowEvents/WindowResizeEvent.h"
#include "../../EventSystem/EventDispatcher.h"
#include "../../InputManager/InputManager.h"
#include "../../LogMessages/EngineLogMessages.h"

namespace engine
{
	Window::Window()
	{
	}

	Window::~Window()
	{
		ShutDown();
	}

	bool Window::Initialize(IN const WindowProperties& oWindowProperties)
	{
		graphics::OpenGLContext oOpenGLContext;
		if (!oOpenGLContext.InitializeOpenGLContext())
			return false;

		m_pWindow = glfwCreateWindow(oWindowProperties.m_nWidth, oWindowProperties.m_nHeight,
			oWindowProperties.m_strTitle.c_str()
			, nullptr, nullptr);

		if (!m_pWindow)
		{
			const char* pDescription = nullptr;
			const int nErrorCode = glfwGetError(&pDescription);

			LOG_ERROR(ENGINE_LOG_WINDOW_CREATE_FAILED, oWindowProperties.m_strTitle, oWindowProperties.m_nWidth,
				oWindowProperties.m_nHeight, nErrorCode, pDescription ? pDescription : "unknown");

			return false;
		}

		LOG_INFO(ENGINE_LOG_WINDOW_CREATED, oWindowProperties.m_strTitle, oWindowProperties.m_nWidth, oWindowProperties.m_nHeight);

		glfwMakeContextCurrent(m_pWindow);
		glfwSetWindowUserPointer(m_pWindow, reinterpret_cast<void*>(this));

		if (!oOpenGLContext.InitializeGlad())
			return false;

		oOpenGLContext.DisplayOpenGLContextInfo();

		glfwSetWindowCloseCallback(m_pWindow, [](GLFWwindow*)
		{
			events::WindowCloseEvent oWindowCloseEvent;
			SUBMIT_EVENT(oWindowCloseEvent);
		});

		glfwSetFramebufferSizeCallback(m_pWindow, [](GLFWwindow* pWindow, int nWidth, int nHeight)
		{
			events::WindowResizeEvent oWindowResizeEvent(nWidth, nHeight);
			SUBMIT_EVENT(oWindowResizeEvent);

			glViewport(0, 0, nWidth, nHeight);

			const Window& oWindow = *reinterpret_cast<const Window*>(glfwGetWindowUserPointer(pWindow));
			oWindow.m_oGraphicsContext.SetViewport(nWidth, nHeight);
		});

		glfwSetKeyCallback(m_pWindow, [](GLFWwindow*, int nKey, int, int nAction, int)
		{
			auto& inputManager = InputManager::GetInstance();

			if (nAction == GLFW_PRESS)
				inputManager.SetKeyPressed(nKey, true);

			else if (nAction == GLFW_RELEASE)
				inputManager.SetKeyPressed(nKey, false);
		});

		glViewport(0, 0, oWindowProperties.m_nWidth, oWindowProperties.m_nHeight);
		m_oGraphicsContext.SetViewport(oWindowProperties.m_nWidth, oWindowProperties.m_nHeight);

		return true;
	}

	void Window::ShutDown()
	{
		glfwDestroyWindow(m_pWindow);
		glfwTerminate();
	}

	void Window::OnUpdate()
	{
		glfwPollEvents();
		glfwSwapBuffers(m_pWindow);
	}

	const GLFWwindow* Window::GetNativeWindow() const
	{
		return m_pWindow;
	}
}