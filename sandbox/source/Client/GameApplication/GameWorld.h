#pragma once

#include <Common/Common.h>
#include <GameShared/Player.h>
#include <unordered_map>
#include <vector>

class GameWorld final : public common::NonCopyableObject
{
public:
	GameWorld();
	~GameWorld();

public:
	void ApplySnapshot(IN const std::vector<gameShared::Player>& oPlayers);
	const std::unordered_map<uint32_t, gameShared::Player>& GetPlayers() const;

private:
	std::unordered_map<uint32_t, gameShared::Player> m_oPlayers;
};