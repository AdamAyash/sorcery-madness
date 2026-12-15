#pragma once

namespace networking
{
	// Maximum packet size
	constexpr size_t n_MAX_PACKET_SIZE = 1024;
	constexpr uint32_t n_MAX_PACKET_RETRY_TIMEOUT_IN_SECONDS = 3;
	constexpr uint32_t n_MAX_PACKET_RETRY_COUNT = 3;
	constexpr uint32_t n_MAX_PACKET_RETRY_TIMEOUT_IN_SECONDS_FOR_UNLIMITED_POLICY = 30;

	//Protocol
	constexpr uint32_t n_PROTOCOL_MAGIC = 0x534D4144;   // 'SMAD'
	constexpr uint16_t s_PROTOCOL_VERSION = 2;

	constexpr size_t n_RECEIVED_HISTORY_SIZE = 64;

	constexpr uint32_t n_MAX_PLAYER_SESSIONS_SUPPORTED = 5;
}