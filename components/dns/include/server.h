#pragma once

#include <stdint.h>
#include <stddef.h>

typedef void * dns_server_t;
typedef uint16_t transaction_id_t;
typedef const char * domain_t;

typedef struct msg {
    uint8_t *buf;
    size_t len;
} msg_t;

typedef enum DnsResult {
    DNS_RESULT_OK = 0,
    DNS_RESULT_BLOCKED = 1,
    DNS_RESULT_ERR = -1,
    DNS_RESULT_INVALID_ARG = -2,
    DNS_RESULT_NOT_FOUND = -3,
} dns_result_t;

dns_server_t dns_server_init(void);
void dns_server_free(dns_server_t dns);

dns_result_t dns_domain_block(dns_server_t dns, domain_t domain);
bool dns_domain_is_blocked(dns_server_t dns, domain_t domain);
void dns_domain_unblock(dns_server_t dns, domain_t domain);

dns_result_t dns_process(dns_server_t dns, const msg_t *req, msg_t *resp);

transaction_id_t dns_get_transaction_id(const msg_t *req);
void dns_set_transaction_id(msg_t *req, transaction_id_t transaction_id);
domain_t dns_get_domain(const msg_t *req);