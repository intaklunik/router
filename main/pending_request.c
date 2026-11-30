#include "pending_request.h"

#define MAX_PENDING_REQUESTS 10

typedef struct pending_request {
    struct sockaddr_in addr;
    transaction_id_t transaction_id;
} pending_request_t;

static pending_request_t pending_requests[MAX_PENDING_REQUESTS];

void router_add_pending_request(msg_t *req, struct sockaddr_in *addr) {

}

void router_remove_pending_request(msg_t *req, struct sockaddr_in *addr) {

}
