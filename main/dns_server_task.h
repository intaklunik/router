#pragma once

#include "esp_err.h"
#include "app_context.h"

void router_dns_server_stop(app_context_t *ctx);
esp_err_t router_dns_server_start(app_context_t *ctx, esp_ip_addr_t ip);