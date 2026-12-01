#pragma once

#include "esp_err.h"
#include "lwip/sockets.h"
#include "server.h"

#define MAX_PENDING_REQUESTS 10

void router_init_pending_requests();
void router_free_pending_requests();
esp_err_t router_add_pending_request(msg_t *req, struct sockaddr_in *addr);
esp_err_t router_remove_pending_request(msg_t *req, struct sockaddr_in *addr);