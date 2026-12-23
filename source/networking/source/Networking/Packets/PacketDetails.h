#pragma once

#include "PacketRetryPolicy.h"
#include "PacketSendStrategy.h"
#include "PacketTypes.h"
#include "PacketCategory.h"

namespace networking
{
	struct PacketDetails
	{
		PacketRetryPolicy ePacketRetryPolicy = PacketRetryPolicy::Limited;
		PacketSendStrategy ePacketSendStrategy = PacketSendStrategy::Unreliable;
		PacketCategory ePacketCategory = PacketCategory::Undefined;
	};

	constexpr PacketDetails GetPacketDetails(const PacketTypes ePacketTypes)
	{
		switch (ePacketTypes)
		{
		case PacketTypes::Connect:
			return { PacketRetryPolicy::Unlimited, PacketSendStrategy::Reliable, PacketCategory::System };
		case PacketTypes::Disconnect:
			return { PacketRetryPolicy::Limited, PacketSendStrategy::Unreliable, PacketCategory::System };
		case PacketTypes::MovePlayer:
			return { PacketRetryPolicy::Limited, PacketSendStrategy::Unreliable, PacketCategory::Game };

		default:
			return {};
		}
	}
}