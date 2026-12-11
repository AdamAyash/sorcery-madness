#pragma once

#include <Common/Common.h>
#include "../Serialization/PacketReader.h"
#include "ReceivedPacket.h"
#include "Packet.h"
#include "../LogMessages/NetworkingLogMessages.h"
#include <typeinfo>

namespace networking
{
	class Packet;

	class PacketFactory
	{
	public:
		PacketFactory() = default;
		~PacketFactory() = default;

	public:
		common::Scope<Packet> ConstructPacket(const IN ReceivedPacket& oRecievedPacket);

	private:
		template<class TPacket>
		common::Scope<TPacket> Deserialize(const std::vector<uint8_t>& oPacketPayload)
		{
			static_assert(std::is_convertible_v<TPacket*, Packet*>, "TEvent must publicly inherit from Event");

			PacketReader oPacketReader(oPacketPayload);
			common::Scope<TPacket> pPacket = common::CreateScope<TPacket>();

			if (!pPacket->Deserialize(oPacketReader))
			{
				LOG_DEBUG(NET_LOG_PACKET_PAYLOAD_READ_FAILED, typeid(TPacket).name());
				return nullptr;
			}

			return pPacket;
		}
	};
}