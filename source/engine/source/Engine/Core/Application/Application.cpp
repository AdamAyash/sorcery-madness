#include "Application.h"
#include "../../Layers/Base/ILayer.h"
#include "../../EventSystem/EventDispatcher.h"
#include "../../ResourceManager/ResourceManager.h"
#include "../../LogMessages/EngineLogMessages.h"

namespace engine
{
	Application::Application()
	{
	}

	Application::~Application()
	{
	}

	bool Application::Initialize()
	{
		common::Logger::Init("Application");

		m_pWindow = common::CreateScope<Window>();

		WindowProperties oWindowProperties;
		if (!m_pWindow->Initialize(oWindowProperties))
		{
			LOG_ERROR(ENGINE_LOG_WINDOW_INIT_FAILED, oWindowProperties.m_strTitle, oWindowProperties.m_nWidth,
				oWindowProperties.m_nHeight);

			return false;
		}

		m_pRenderer2D = common::CreateScopeFromRaw<graphics::Renderer2D>(new graphics::Renderer2D());
		if (!m_pRenderer2D->Initialize())
		{
			LOG_ERROR(ENGINE_LOG_RENDERER_INIT_FAILED);
			return false;
		}

		m_pLayerStack = common::CreateScope<LayerStack>();

		REGISTER_EVENT_LISTENER(this);

		m_bIsRunning = true;

		return true;
	}

	void Application::Run()
	{
		if (!Initialize())
		{
			LOG_ERROR(ENGINE_LOG_APPLICATION_INIT_FAILED);
			return;
		}

		while (m_bIsRunning)
		{
			OnUpdate();
			Draw();

			m_pWindow->OnUpdate();
		}

		ShutDown();
	}

	void Application::OnEvent(IN events::Event &oEvent)
	{
		events::EventDispatcher oEventDispatcher(oEvent);
		oEventDispatcher.Dispatch<events::WindowCloseEvent>(BIND_EVENT(Application::OnWindowClose));
		oEventDispatcher.Dispatch<events::WindowResizeEvent>(BIND_EVENT(Application::OnWindowResize));

		m_pLayerStack->OnEvent(oEvent);
	}

	void Application::OnUpdate()
	{
		m_oGameTime.Calculate();

		m_pLayerStack->OnUpdate(m_oGameTime);
	}

	void Application::Draw()
	{
		m_pLayerStack->Draw(*m_pRenderer2D.get());
		m_pRenderer2D->Draw();
	}

	bool Application::PushLayer(ILayer *pLayer)
	{
		return m_pLayerStack->PushLayer(pLayer);
	}

	void Application::PopLayer(IN ILayer* pLayer)
	{
		m_pLayerStack->PopLayer(pLayer);
	}

	bool Application::OnWindowClose(IN const events::WindowCloseEvent&)
	{
		m_bIsRunning = false;
		return true;
	}

	bool Application::OnWindowResize(IN const events::WindowResizeEvent&)
	{
		return true;
	}

	void Application::ShutDown()
	{
		UNREGISTER_EVENT_LISTENER(this);

		m_pLayerStack->Clear();
		ResourceManager::GetInstance().Clear();
	}
}