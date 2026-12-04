#pragma once

#include "server.h"

typedef struct app_context {
    bool stop;
    dns_server_t server;
    esp_ip4_addr_t ip;
} app_context_t;