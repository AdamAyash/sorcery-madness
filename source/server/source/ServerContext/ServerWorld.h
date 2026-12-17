#pragma once

#include <Common/Common.h>
#include <GameShared/Player.h>
#include <unordered_map>

class ServerWorld final : public common::NonCopyableObject
{
public:
	ServerWorld() = default;
	~ServerWorld() = default;

public:
	void AddPlayer(IN const uint32_t nSessionId);
	const std::vector<gameShared::Player> GetPlayers() const;

private:
	std::unordered_map<uint32_t, gameShared::Player> m_oPlayersMap;
};