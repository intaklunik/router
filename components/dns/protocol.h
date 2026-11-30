#pragma once

#include <stdint.h>

typedef struct __attribute__((packed)) dns_header {
    uint16_t id;
    uint16_t flags;
    uint16_t qdcount;
    uint16_t ancount;
    uint16_t nscount;
    uint16_t arcount;
} dns_header_t;



#define DNS_UDP_PACKET_SIZE 512
#define DNS_PORT 53


#define DNS_HEADER_SIZE 12
#define DNS_QNAME_MAX_SIZE 255

#define __DNS_SET_FLAG(flag, val, bits, shift) ((flag) = ((val & ((1U << bits) - 1)) << shift))

#define DNS_FLAGS_SET_RESPONSE(flag) (flag |= (1U << 15))
#define DNS_FLAGS_GET_OPCODE(flag) (flag & (1U << 14))
#define DNS_FLAGS_SET_AA(flag, val)
#define DNS_FLAGS_SET_TC(flag, val)
#define DNS_FLAGS_SET_RA(flag, val)
#define DNS_FLAGS_SET_RCODE(flag, val)

#define DNS_HDR_QR_QUERY 0
#define DNS_HDR_QR_RESP 1
#define DNS_HDR_OPCODE_STD 0
#define DNS_HDR_AA_NOT_AUTH 0
#define DNS_HDR_AA_AUTH 1
#define DNS_HDR_TC_NOT_TRUNC 0
#define DNS_HDR_TC_TRUNC 1
#define DNS_HDR_RD_ITER 0
#define DNS_HDR_RD_REC 1
#define DNS_HDR_RA_NO_REC 0
#define DNS_HDR_RA_REC 1 
#define DNS_HDR_RCODE_NO_ERROR 0
#define DNS_HDR_RCODE_FORMAT_INCORRECT 1
#define DNS_HDR_RCODE_SERVER_FAIL 2
#define DNS_HDR_RCODE_DOMAIN_NOT_EXIST 3
#define DNS_HDR_RCODE_QUERY_NOT_IMPLEMENTED 4
#define DNS_HDR_RCODE_QUERY_REFUSED 5