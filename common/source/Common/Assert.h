#pragma once

#include "Logger/Logger.h"
#include "LogMessages/CommonLogMessages.h"

#ifdef DEBUG
#define ASSERT(expression)                                                                       \
    if (!(expression))                                                                           \
    {                                                                                            \
        LOG_ERROR(COMMON_LOG_ASSERTION_FAILED, #expression, __FILE__, __LINE__);                 \
        __debugbreak();                                                                          \
    }
#else
#define ASSERT(expression)
#endif
