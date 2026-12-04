#include <stdio.h>
#include "esp_log.h"
#include "pending_request.h"

typedef struct pending_request {
    struct sockaddr_in addr;
    transaction_id_t id;
    transaction_id_t id_orig;
    bool free;
    struct pending_request *next;
} pending_request_t;

static pending_request_t pending_requests[MAX_PENDING_REQUESTS];
static pending_request_t *pending_requests_free_list = NULL;

void router_init_pending_requests() {
    for (int i = 0; i < MAX_PENDING_REQUESTS - 1; ++i) {
        pending_requests[i].next = &pending_requests[i + 1];
        pending_requests[i].free = true;
        pending_requests[i].id = i;
    }
    pending_requests[MAX_PENDING_REQUESTS - 1].id = MAX_PENDING_REQUESTS - 1;
    pending_requests[MAX_PENDING_REQUESTS - 1].next = NULL;
    pending_requests[MAX_PENDING_REQUESTS - 1].free = true;

    pending_requests_free_list = &pending_requests[0];
}

void router_free_pending_requests() {
    router_init_pending_requests();
}

esp_err_t router_add_pending_request(msg_t *req, struct sockaddr_in *addr) {
    if (pending_requests_free_list == NULL) {
        ESP_LOGI("DNS", "No free pending request slots available");
        return ESP_ERR_NO_MEM;
    }

    pending_request_t *pending_request = pending_requests_free_list;
    pending_requests_free_list = pending_request->next;
    pending_request->next = NULL;
    pending_request->free = false;

    pending_request->id_orig = dns_get_transaction_id(req);
    memcpy(&pending_request->addr, addr, sizeof(struct sockaddr_in));
    dns_set_transaction_id(req, pending_request->id);

    return ESP_OK;
}

esp_err_t router_remove_pending_request(msg_t *req, struct sockaddr_in *addr) {
    transaction_id_t id = dns_get_transaction_id(req);
    
    if (id >= MAX_PENDING_REQUESTS || pending_requests[id].free) {
        ESP_LOGE("DNS", "Invalid or free pending request ID: %u", id);
        return ESP_ERR_INVALID_ARG;
    }

    pending_request_t *pending_request = &pending_requests[id];
    pending_request->next = pending_requests_free_list;
    pending_requests_free_list = pending_request;
    pending_request->free = true;

    dns_set_transaction_id(req, pending_request->id_orig);
    memcpy(addr, &pending_request->addr, sizeof(struct sockaddr_in));

    return ESP_OK;
}
