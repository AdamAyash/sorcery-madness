#include "GameContext.h"

GameContext::GameContext()
{
}

GameContext::~GameContext()
{
}

int GameContext::GetSessionId() const
{
	return m_nSessionId;
}

void GameContext::SetSessionId(IN const int nSessionId)
{
	m_nSessionId = nSessionId;
}