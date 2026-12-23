#pragma once

#include <Common/Common.h>

namespace gameShared
{
	class Player final : public common::ISerializable
	{
	public:
		Player();
		~Player();

	public:
		 bool Serialize(IN common::PacketWriter& oWriter) const override;
		 bool Deserialize(IN common::PacketReader& oReader) override;

		 size_t GetSize() const override;

	public:
		uint32_t nSessionId = 0;
		float fPositionX =  0.0f;
		float fPositionY = 0.0f;

		float fVelocity = 64.0f;
	};
}
