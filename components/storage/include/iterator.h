#pragma once

#include "stdint.h"

typedef struct storage_iter {
    int32_t index;
} storage_iter_t;


storage_iter_t storage_get_iter(void);