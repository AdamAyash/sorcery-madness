#pragma once

#include <Common/Common.h>

namespace engine::graphics
{
    class GraphicsContext final : public common::NonCopyableObject
    {
    private:
        GraphicsContext();

    public:
        ~GraphicsContext() = default;

    public:
        static GraphicsContext& GetInstance();

        void SetViewport(IN const int nWidth, IN const int nHeight);
        int GetViewportWidth() const;
        int GetViewportHeight() const;
        float GetAspectRatio() const;

    private:
        int m_nViewportWidth = 0;
        int m_nViewportHeight = 0;
    };
}