#pragma once

#include <Common/Common.h>
#include "VertexArray.h"

namespace engine::graphics
{
	class OpenGLQuad final : public OpenGLObject
	{
	public:
		OpenGLQuad();
		virtual ~OpenGLQuad();

	public:
		void Generate() override;
		void Bind() const override;
		void UnBind() const override;
		void Destroy()	override;

	public:
		common::Scope<VertexArray> m_pVertexArray = nullptr;
	};
}