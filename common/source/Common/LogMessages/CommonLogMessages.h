#pragma once

#include "../Logger/Logger.h"

// Log messages of the Common project.
// Format: "What happened | Key: {0} | Key: {1}". Errors and warnings start with [Class::Method].

#define COMMON_LOG_ASSERTION_FAILED		LOG_WITH_FUNCTION("Assertion failed | Expression: {0} | File: {1} | Line: {2}")
