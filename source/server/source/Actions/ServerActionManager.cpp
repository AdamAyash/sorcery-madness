#include "ServerActionManager.h"

ServerActionManager& ServerActionManager::GetInstance()
{
	static ServerActionManager oServerActionManager;
	return oServerActionManager;
}