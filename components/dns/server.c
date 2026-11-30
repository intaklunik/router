#include <string.h>
#include "server.h"
#include "protocol.h"

typedef struct dns {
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

}

dns_result_t dns_domain_block(dns_server_t dns, domain_t domain) {
    return DNS_RESULT_OK;
}

bool dns_domain_is_blocked(dns_server_t dns, domain_t domain) {
    return false;
}

void dns_domain_unblock(dns_server_t dns, domain_t domain) {

}

dns_result_t dns_process(dns_server_t dns, const msg_t *req, msg_t *resp) {
    return DNS_RESULT_OK;
}

transaction_id_t dns_get_transaction_id(const msg_t *req) {
    return (transaction_id_t) *req->buf;
}

void dns_set_transaction_id(msg_t *req, transaction_id_t transaction_id) {
    
}