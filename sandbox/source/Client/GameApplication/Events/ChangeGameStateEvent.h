#pragma once

#include <Engine/EventSystem/Event.h>

class ChangeGameStateEvent : public engine::events::Event
{
public:
	ChangeGameStateEvent();
	~ChangeGameStateEvent();

public:

public:
	EVENT(ChangeGameStateEvent)

private:
};