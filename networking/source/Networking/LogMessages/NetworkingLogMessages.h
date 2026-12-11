#pragma once

#include <Common/Logger/Logger.h>

// Log messages of the Networking project.
// Format: "What happened | Key: {0} | Key: {1}". Errors and warnings start with [Class::Method].
// Levels: LOG_WARN for bad data from the network, LOG_ERROR for local failures,
// LOG_DEBUG where a failure is only passed up and the caller logs it with more context.

// Endpoint
#define NET_LOG_PROTOCOL_VERSION					"Protocol version: {0}"
#define NET_LOG_WINSOCK_INIT_FAILED					LOG_WITH_FUNCTION("Failed to initialize the Winsock context")
#define NET_LOG_WINSOCK_STARTUP_FAILED				LOG_WITH_FUNCTION("WSAStartup failed | Error: {0}")

// Sending
#define NET_LOG_PACKET_SENT							"Packet sent | Type: {0} | RequestId: {1} | Size: {2} bytes | To: {3}"
#define NET_LOG_PACKET_RESENT						"Packet resent | Type: {0} | RequestId: {1} | Size: {2} bytes | To: {3}"
#define NET_LOG_PACKET_SERIALIZE_FAILED				LOG_WITH_FUNCTION("Failed to serialize packet | Type: {0} | RequestId: {1}")
#define NET_LOG_PACKET_SEND_FAILED					LOG_WITH_FUNCTION("Failed to send packet | Type: {0} | RequestId: {1} | To: {2}")
#define NET_LOG_PACKET_RESEND_FAILED				LOG_WITH_FUNCTION("Failed to resend packet | Type: {0} | RequestId: {1} | To: {2}")
#define NET_LOG_PACKET_DROPPED_AFTER_RETRIES		LOG_WITH_FUNCTION("Reliable packet dropped after {0} retries | Type: {1} | RequestId: {2} | To: {3}")
#define NET_LOG_PACKET_DROPPED_AFTER_TIMEOUT		LOG_WITH_FUNCTION("Reliable packet dropped after a retry timeout of {0} s | Type: {1} | RequestId: {2} | To: {3}")

// Receiving
#define NET_LOG_PACKET_RECEIVED						"Packet received | Type: {0} | RequestId: {1} | Size: {2} bytes | From: {3}"
#define NET_LOG_PACKET_DUPLICATE					LOG_WITH_FUNCTION("Duplicate packet ignored | Type: {0} | RequestId: {1} | From: {2}")
#define NET_LOG_PACKET_TOO_SHORT_FOR_HEADER			LOG_WITH_FUNCTION("Packet is too short for a header | Expected: at least {0} bytes | Received: {1} bytes")
#define NET_LOG_PACKET_DROPPED_INVALID_HEADER		LOG_WITH_FUNCTION("Packet dropped: invalid header | Size: {0} bytes | From: {1}")
#define NET_LOG_PACKET_DROPPED_INVALID_PAYLOAD		LOG_WITH_FUNCTION("Packet dropped: invalid payload | Type: {0} | RequestId: {1} | From: {2}")
#define NET_LOG_PACKET_PROCESS_FAILED				LOG_WITH_FUNCTION("Failed to process packet | Type: {0} | RequestId: {1} | From: {2}")

// Packets and serialization
#define NET_LOG_PACKET_UNKNOWN_TYPE					LOG_WITH_FUNCTION("Unknown packet type | Type: {0} | RequestId: {1} | From: {2}")
#define NET_LOG_PACKET_DESERIALIZE_FAILED			LOG_WITH_FUNCTION("Failed to deserialize packet | Type: {0} | RequestId: {1} | From: {2}")
#define NET_LOG_PACKET_PAYLOAD_READ_FAILED			LOG_WITH_FUNCTION("Failed to read packet payload | Packet: {0}")
#define NET_LOG_PACKET_HEADER_WRITE_FAILED			LOG_WITH_FUNCTION("Failed to write packet header | Type: {0}")
#define NET_LOG_PACKET_HEADER_READ_FAILED			LOG_WITH_FUNCTION("Failed to read packet header")
#define NET_LOG_PACKET_HEADER_FIELD_READ_FAILED		LOG_WITH_FUNCTION("Failed to read packet header field | Field: {0}")
#define NET_LOG_READER_AT_END						LOG_WITH_FUNCTION("Nothing left to read | Offset: {0} | Buffer size: {1} bytes")
#define NET_LOG_READER_NOT_ENOUGH_DATA				LOG_WITH_FUNCTION("Not enough data to read | Requested: {0} bytes | Offset: {1} | Buffer size: {2} bytes")

// Sockets
#define NET_LOG_SOCKET_RESOLVE_FAILED				LOG_WITH_FUNCTION("Failed to resolve address | Address: {0}:{1} | Error: {2}")
#define NET_LOG_SOCKET_NON_BLOCKING_FAILED			LOG_WITH_FUNCTION("Failed to switch socket to non-blocking mode | Error: {0}")
#define NET_LOG_SOCKET_CREATE_FAILED				LOG_WITH_FUNCTION("Failed to create socket | Address: {0}:{1}")
#define NET_LOG_SOCKET_OPEN_FAILED					LOG_WITH_FUNCTION("Failed to open socket | Address: {0}:{1}")
#define NET_LOG_SOCKET_BIND_FAILED					LOG_WITH_FUNCTION("Failed to bind socket | Address: {0}:{1} | Error: {2}")
#define NET_LOG_SOCKET_INVALID						LOG_WITH_FUNCTION("Socket is closed or invalid")
#define NET_LOG_SOCKET_INVALID_SEND_SIZE			LOG_WITH_FUNCTION("Invalid send size | Size: {0} bytes")
#define NET_LOG_SOCKET_SEND_FAILED					LOG_WITH_FUNCTION("sendto failed | Size: {0} bytes | To: {1} | Error: {2}")
#define NET_LOG_SOCKET_RECEIVE_FAILED				LOG_WITH_FUNCTION("recvfrom failed | Error: {0}")
