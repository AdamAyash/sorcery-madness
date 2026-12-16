#pragma once

#include <Common/Logger/Logger.h>

// Startup
#define SERVER_LOG_START_FAILED						LOG_WITH_FUNCTION("Failed to start the server")
#define SERVER_LOG_NETWORK_START_FAILED				LOG_WITH_FUNCTION("Failed to start the network endpoint")
#define SERVER_LOG_STARTING							"Server is starting..."
#define SERVER_LOG_SOCKET_OPEN_FAILED				LOG_WITH_FUNCTION("Failed to open the server socket | Address: {0}:{1}")
#define SERVER_LOG_STARTED							"Server started | Address: {0}:{1}"

// Actions
#define SERVER_LOG_PACKET_NOT_QUEUED				LOG_WITH_FUNCTION("Packet not queued as an action | Type: {0} | RequestId: {1} | From: {2}")
#define SERVER_LOG_PACKET_CONSTRUCT_FAILED			LOG_WITH_FUNCTION("No packet constructed | Type: {0} | RequestId: {1} | From: {2}")
#define SERVER_LOG_NO_ACTION_FOR_PACKET				LOG_WITH_FUNCTION("No action for packet type | Type: {0} | RequestId: {1} | From: {2}")
#define SERVER_LOG_ACTION_FAILED					LOG_WITH_FUNCTION("Action failed | Action: {0}")

// Sessions
#define SERVER_LOG_CLIENT_CONNECTED					"Client connected | SessionId: {0} | From: {1}"
#define SERVER_LOG_CONNECTION_ACCEPTED_SEND_FAILED	LOG_WITH_FUNCTION("Failed to send ConnectionAccepted | SessionId: {0} | To: {1}")
#define SERVER_LOG_SERVER_FULL						LOG_WITH_FUNCTION("Connection rejected: server is full | Sessions: {0} | From: {1}")
#define SERVER_LOG_CLIENT_ALREADY_CONNECTED			LOG_WITH_FUNCTION("Connection rejected: client is already connected | From: {0}")
