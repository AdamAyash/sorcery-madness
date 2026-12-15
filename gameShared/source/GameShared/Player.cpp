#include "Player.h"

namespace gameShared
{
	Player::Player()
	{
	}

	Player::~Player()
	{
	}

	bool Player::Serialize(IN common::PacketWriter& oWriter) const
	{
		oWriter.WriteInteger(nSessionId);
		oWriter.WriteFloat(fPositionX);
		oWriter.WriteFloat(fPositionY);

		return true;
	}

	bool Player::Deserialize(IN common::PacketReader& oReader)
	{
		if(!oReader.ReadInteger(nSessionId))
			return false;

		if (!oReader.ReadFloat(fPositionX))
			return false;

		if (!oReader.ReadFloat(fPositionY))
			return false;

		return true;
	}

	size_t Player::GetSize() const
	{
		return sizeof(uint32_t) + sizeof(uint32_t) + sizeof(uint32_t);
	}
} 
