#include "InputManager.h"
#include "../Core/Application/Window.h"

namespace engine
{
	InputManager::InputManager()
	{
	}

	InputManager::~InputManager()
	{
	}

	InputManager& InputManager::GetInstance()
	{
		static InputManager oInputManager;
		return oInputManager;
	}

	bool InputManager::IsKeyPressed(IN const int nKeyCode) const
	{
		if (nKeyCode < 0 || nKeyCode >= (int)m_oKeys.size())
			return false;

		return m_oKeys[nKeyCode];
	}
	
	void InputManager::SetKeyPressed(IN const int nKeyCode, IN const bool bIsPressed)
	{
		if (nKeyCode < 0 || nKeyCode >= (int)m_oKeys.size()) 
			return;

		m_oKeys[nKeyCode] = bIsPressed;
	}
}