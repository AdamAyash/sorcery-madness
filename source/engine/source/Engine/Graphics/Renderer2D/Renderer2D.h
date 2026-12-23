#pragma once

#include <Common/Common.h>
#include "../OpenGL/OpenGLQuad.h"
#include "../OpenGL/Shader.h"
#include "../../GameObjects/Transform.h"
#include "../../GameObjects/Material.h"
#include "../GraphicsContext.h"
#include "../Camera2D/Camera2D.h"

namespace engine
{
	class Application;

	namespace graphics
	{
		struct RenderCommand
		{
			RenderCommand()
			{
			}

			Transform oTransform;
			common::Reference<Material> pMaterial = nullptr;
		};

		class Renderer2D final : public common::NonCopyableObject
		{
		private:
			Renderer2D();

		public:
			~Renderer2D();

		public:
			bool Initialize();
			void BeginScene(IN const Camera2D* pCamera2D = nullptr);
			void Submit(IN const RenderCommand& oRenderCommand);
			void EndScene();

		private:
			void Draw();

		private:
			OpenGLQuad m_oOpenGLQuad;
			glm::mat4 m_oProjectionMatrix = glm::mat4(1);
			glm::mat4 m_oViewMatrix = glm::mat4(1);
			std::vector<RenderCommand> m_oRenderCommands;

			GraphicsContext& m_oGraphicsContext = GraphicsContext::GetInstance();

			friend Application;
		};
	}
}