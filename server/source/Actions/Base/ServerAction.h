#pragma once

#include <Networking/Socket/SocketAddress.h>
#include "../../ServerContext/ServerContext.h"

class ServerAction
{
protected:
	ServerAction(const IN networking::SocketAddress& oClientAddress)
		: m_oClientAddress(oClientAddress)
	{
	}

public:
	virtual ~ServerAction()
	{
	}

public:
	virtual bool Execute(IN ServerContext& oServerContext) PURE;

protected:
	networking::SocketAddress m_oClientAddress;
};