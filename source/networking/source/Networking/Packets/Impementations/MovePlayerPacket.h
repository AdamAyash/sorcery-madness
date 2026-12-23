#pragma once

#include "../Packet.h"

namespace networking
{
	class MovePlayerPacket final : public Packet
	{
	public:
		MovePlayerPacket();
		~MovePlayerPacket() = default;

	public:
		bool Serialize(IN common::PacketWriter& oWriter) const override;
		bool Deserialize(IN common::PacketReader& oReader) override;
		size_t GetSize() const override;

	public:

		uint32_t nSessionId = 0;

		float fMovePositionX = 0;
		float fMovePositionY = 0;

		double dDeltaTime = 0.0;
	};
}