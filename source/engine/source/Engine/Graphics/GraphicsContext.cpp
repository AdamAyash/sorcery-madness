#include "GraphicsContext.h"

namespace engine::graphics
{
    GraphicsContext::GraphicsContext()
	{
	}

    GraphicsContext& GraphicsContext::GetInstance()
    {
        static GraphicsContext oGraphicsContext;
        return oGraphicsContext;
    }

    void GraphicsContext::SetViewport(IN const int nWidth, IN const int nHeight)
    {
        m_nViewportWidth = nWidth;
        m_nViewportHeight = nHeight;
    }

    int GraphicsContext::GetViewportWidth() const
    {
        return m_nViewportWidth;
    }

    int GraphicsContext::GetViewportHeight() const
    {
        return m_nViewportHeight;
    }

    float GraphicsContext::GetAspectRatio() const
    {
        if (m_nViewportHeight == 0)
            return 0.0f;

        return static_cast<float>(m_nViewportWidth) / static_cast<float>(m_nViewportHeight);
    }
}