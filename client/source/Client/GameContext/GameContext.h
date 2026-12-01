#pragma once

#include <Common/Common.h>
#include "../ClientConnectionStatuses.h"
#include <mat4x4.hpp>

class GameContext final : public common::NonCopyableObject
{
public:
	GameContext();
	~GameContext();

public:
	int GetSessionId() const;
	void SetSessionId(IN const int nSessionId);

private:
	int m_nSessionId = 0;

public:
};