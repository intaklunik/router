#include <string.h>
#include "endian.h"
#include "esp_log.h"
#include "server.h"
#include "protocol.h"
#include "domain_info.h"

typedef struct dns { // TODO

} dns_t;

dns_t server;

static bool dns_is_valid_data(uint8_t *data, size_t len) {
    if (len < 17) { // header 12, qname 1(0x00 min), qtype 2, qclass 2
        return false;
    }
    dns_header_t *hdr = (dns_header_t *)data;
    // if (hdr->opcode != 0) {
    //     printf("OPCODE is not 0\n");
    //     return false;
    // }

    return true;
}

static domain_t dns_parse_domain(uint8_t *data) {
    const char *qname = (char *)data + DNS_HEADER_SIZE;
    static char domain[DNS_QNAME_MAX_SIZE];
    strcpy(domain, qname + 1);
    uint8_t count = qname[0];

    for (char *d = domain + count; *d; d += count + 1) {
        count = *d;
        *d = '.';
    }

    return domain;
}

static void dns_generate_response_blocked(uint8_t *src, size_t src_len, uint8_t **dst, size_t *dst_len) {
    dns_header_t *hdr = (dns_header_t *)src;

    DNS_FLAGS_SET_RESPONSE(hdr->flags);
    DNS_FLAGS_SET_AA(hdr->flags, DNS_HDR_AA_NOT_AUTH);
    DNS_FLAGS_SET_TC(hdr->flags, DNS_HDR_TC_NOT_TRUNC);
    DNS_FLAGS_SET_RA(hdr->flags, DNS_HDR_RA_NO_REC);
    DNS_FLAGS_SET_RCODE(hdr->flags, DNS_HDR_RCODE_QUERY_REFUSED);
    hdr->ancount = 0;

    *dst_len = src_len;
    *dst = src;
}

dns_server_t dns_server_init(void) {
    return &server;
}

void dns_server_free(dns_server_t dns) {
    dns_server_init();
}

dns_result_t dns_domain_block(dns_server_t dns, domain_t domain) {
    if (!dns || !domain) {
        return DNS_RESULT_INVALID_ARG;
    }

    return storage_new_domain_record(domain);
}

bool dns_domain_is_blocked(dns_server_t dns, domain_t domain) {
    return storage_find_domain(domain);
}

void dns_domain_unblock(dns_server_t dns, domain_t domain) {
    if (!dns || !domain) {
        return;
    }

    storage_remove_domain_record(domain);
}

dns_result_t dns_process(dns_server_t dns, const msg_t *req, msg_t *resp) {
    if (!dns_is_valid_data(req->buf, req->len)) {
        return DNS_RESULT_INVALID_ARG;
    }
    
    if (dns_domain_is_blocked(dns, dns_get_domain(req))) {
        if (resp) {
            dns_generate_response_blocked(req->buf, req->len, &resp->buf, &resp->len);
        }
        return DNS_RESULT_BLOCKED;
    }

    return DNS_RESULT_OK;
}

transaction_id_t dns_get_transaction_id(const msg_t *req) {
    transaction_id_t id;
    memcpy(&id, req->buf, sizeof(transaction_id_t));
    
    return ntohs(id);
}

void dns_set_transaction_id(msg_t *req, transaction_id_t transaction_id) {
    transaction_id = htons(transaction_id);
    memcpy(req->buf, &transaction_id, sizeof(transaction_id_t));
}

domain_t dns_get_domain(const msg_t *req) {
    return dns_parse_domain(req->buf);
}