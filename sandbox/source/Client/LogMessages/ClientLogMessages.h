#pragma once

#include <Common/Logger/Logger.h>

// Log messages of the Client (sandbox) project.
// Format: "What happened | Key: {0} | Key: {1}". Errors and warnings start with [Class::Method].
// LOG_DEBUG is used where a failure is only passed up and the caller logs it with more context.

// Application
#define CLIENT_LOG_ENGINE_INIT_FAILED				LOG_WITH_FUNCTION("Failed to initialize the engine")

// Resources and game objects
#define CLIENT_LOG_RESOURCE_LOAD_FAILED				LOG_WITH_FUNCTION("Failed to load resource | Kind: {0} | Name: {1}")
#define CLIENT_LOG_MATERIAL_NOT_FOUND				LOG_WITH_FUNCTION("Material not found | Name: {0}")

// Network client
#define CLIENT_LOG_NETWORK_ALREADY_RUNNING			LOG_WITH_FUNCTION("Network client is already running")
#define CLIENT_LOG_NETWORK_START_FAILED				LOG_WITH_FUNCTION("Failed to start the network client")
#define CLIENT_LOG_NETWORK_STARTING					"Network client is starting..."
#define CLIENT_LOG_NETWORK_SOCKET_OPEN_FAILED		LOG_WITH_FUNCTION("Failed to open the client socket | Server: {0}:{1}")
#define CLIENT_LOG_NETWORK_STARTED					"Network client started | Server: {0}:{1}"
#define CLIENT_LOG_CONNECT_NOT_RUNNING				LOG_WITH_FUNCTION("Cannot connect, the network client is not running | Server: {0}:{1}")
#define CLIENT_LOG_CONNECT_SEND_FAILED				LOG_WITH_FUNCTION("Failed to send the connect request | Server: {0}:{1}")
#define CLIENT_LOG_CONNECTED						"Connected to the server"

// Actions
#define CLIENT_LOG_PACKET_CONSTRUCT_FAILED			LOG_WITH_FUNCTION("No packet constructed | Type: {0} | RequestId: {1}")
#define CLIENT_LOG_NO_ACTION_FOR_PACKET				LOG_WITH_FUNCTION("No action for packet type | Type: {0} | RequestId: {1}")
#define CLIENT_LOG_PACKET_NOT_QUEUED				LOG_WITH_FUNCTION("Packet not queued as an action | Type: {0} | RequestId: {1} | From: {2}")
#define CLIENT_LOG_ACTION_FAILED					LOG_WITH_FUNCTION("Action failed | Action: {0}")
