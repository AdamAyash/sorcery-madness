#pragma once

#include <Common/Common.h>
#include <GameShared/Player.h>

class ServerWorld final : public common::NonCopyableObject
{
public:
	ServerWorld() = default;
	~ServerWorld() = default;

public:
	std::vector<gameShared::Player> m_oPlayers;
};