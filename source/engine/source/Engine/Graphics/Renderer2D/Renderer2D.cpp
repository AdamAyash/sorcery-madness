#include "Renderer2D.h"
#include "../../LogMessages/EngineLogMessages.h"

namespace engine::graphics
{
	Renderer2D::Renderer2D()
	{
	}

	Renderer2D::~Renderer2D()
	{
	}

	bool Renderer2D::Initialize()
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		return true;
	}

	void Renderer2D::BeginScene(IN const Camera2D* pCamera2D)
	{
	}

	void Renderer2D::EndScene()
	{
	}

	void Renderer2D::Submit(IN const RenderCommand &oRenderCommand)
	{
		m_oRenderCommands.push_back(oRenderCommand);
	}

	void Renderer2D::Draw()
	{
		glClearColor(0.1f, 0.1f, 0.15f, 1.0f); // TODO REMOVE
		glClear(GL_COLOR_BUFFER_BIT);

		m_oProjectionMatrix = glm::ortho(0.0, static_cast<double>(m_oGraphicsContext.GetViewportWidth()), 0.0, 
			static_cast<double>(m_oGraphicsContext.GetViewportHeight()));

		m_oOpenGLQuad.Bind();

		for (auto &oRenderCommandIterator : m_oRenderCommands)
		{
			const auto &pMaterial = oRenderCommandIterator.pMaterial;
			if (!pMaterial)
			{
				LOG_ERROR_ONCE(ENGINE_LOG_RENDER_COMMAND_NO_MATERIAL);
				continue;
			}

			pMaterial->SetUniforms("modelMatrix", oRenderCommandIterator.oTransform.GetModelMatrix());
			pMaterial->SetUniforms("projectionMatrix", m_oProjectionMatrix);
			pMaterial->Bind();

			glDrawArrays(GL_TRIANGLES, 0, 6);

			pMaterial->UnBind();
		}

		m_oOpenGLQuad.UnBind();
		m_oRenderCommands.clear();
	}
}