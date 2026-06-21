# Shared utility library. Add more sources here as the toolkit grows.
add_library(utils
        priority_queue.c
        priority_queue.h)

# PUBLIC: anything that links `utils` also gets this directory on its include
# path, so consumers can `#include "priority_queue.h"`.
target_include_directories(utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
