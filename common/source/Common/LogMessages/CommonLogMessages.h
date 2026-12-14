#pragma once

#include "../Logger/Logger.h"

// Log messages of the Common project.
// Format: "What happened | Key: {0} | Key: {1}". Errors and warnings start with [Class::Method].

#define COMMON_LOG_ASSERTION_FAILED						LOG_WITH_FUNCTION("Assertion failed | Expression: {0} | File: {1} | Line: {2}")
#define COMMON_LOG_READER_AT_END						LOG_WITH_FUNCTION("Nothing left to read | Offset: {0} | Buffer size: {1} bytes")
#define COMMON_LOG_READER_NOT_ENOUGH_DATA				LOG_WITH_FUNCTION("Not enough data to read | Requested: {0} bytes | Offset: {1} | Buffer size: {2} bytes")
#define COMMON_LOG_ACTION_FAILED						LOG_WITH_FUNCTION("Action failed | Action: {0}")
#define COMMON_LOG_ACTION_QUEUE_FULL					LOG_WITH_FUNCTION("Action queue is full, action dropped | Action: {0} | Limit: {1}")