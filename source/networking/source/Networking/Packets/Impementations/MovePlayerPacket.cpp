#include "MovePlayerPacket.h"

namespace networking
{
	MovePlayerPacket::MovePlayerPacket()
	{
		oPacketHeader.ePacketType = PacketTypes::MovePlayer;
	}

	bool MovePlayerPacket::Serialize(IN common::PacketWriter& oWriter) const
	{
		if (!BASE::Serialize(oWriter))
			return false;

		oWriter.WriteInteger(nSessionId);
		oWriter.WriteFloat(fMovePositionX);
		oWriter.WriteFloat(fMovePositionY);
		oWriter.WriteDouble(dDeltaTime);

		return true;
	}

	bool MovePlayerPacket::Deserialize(IN common::PacketReader& oReader)
	{
		if (!BASE::Deserialize(oReader))
			return false;

		if (!oReader.ReadInteger(nSessionId))
			return false;

		if(!oReader.ReadFloat(fMovePositionX))
			return false;

		if (!oReader.ReadFloat(fMovePositionY))
			return false;

		if (!oReader.ReadDouble(dDeltaTime))
			return false;

		return true;
	}

	size_t MovePlayerPacket::GetSize() const
	{
		return BASE::GetSize() + sizeof(float) * 2 + sizeof(uint32_t) + sizeof(double);
	}
}