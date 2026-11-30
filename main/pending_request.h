#pragma once

#include "lwip/sockets.h"
#include "server.h"


void router_add_pending_request(msg_t *req, struct sockaddr_in *addr);
void router_remove_pending_request(msg_t *req, struct sockaddr_in *addr);