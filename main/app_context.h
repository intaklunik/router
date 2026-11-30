#pragma once

#include "server.h"

typedef struct app_context {
    bool stop;
    dns_server_t server;
} app_context_t;