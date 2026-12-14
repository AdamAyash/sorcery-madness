#pragma once

#include <Common/Common.h>
#include "EventTypes.h"

namespace engine::events
{
    class Event : public common::NonCopyableObject
    {
    protected:
        Event() = default;
        virtual ~Event() = default;

    public:
        virtual EventTypes GetEventType() const PURE;

    public:
        bool bIsHandled = false;
    };

#define EVENT(type)                                                     \
    static engine::events::EventTypes GetStaticEventType() { return engine::events::EventTypes::type; } \
    engine::events::EventTypes GetEventType() const override { return GetStaticEventType(); }
}