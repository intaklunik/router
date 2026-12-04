#include "unity.h"
#include "string.h"

#include "server.h"


const uint8_t dns_packet[] = { 0xbd, 0xd3, 0x1, 0x0, 0x0, 0x1, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1, 0x8, 0x63, 0x6c, 0x69, 0x65, 0x6e, 0x74, 0x73, 0x32, 0x6, 0x67, 0x6f, 0x6f, 0x67, 0x6c, 0x65, 0x3, 0x63, 0x6f, 0x6d, 0x0, 0x0, 0x41, 0x0, 0x1, 0x0, 0x0, 0x29, 0x5, 0xc0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
const char *dns_packet_domain = "clients2.google.com";
transaction_id_t dns_packet_transaction_id = 0xbdd3;
const uint8_t dns_invalid_packet[] = { 0x00 };


TEST_CASE("Get transaction ID", "[dns]")
{ 
    msg_t req = { 
        .buf = (uint8_t *)dns_packet, 
        .len = sizeof(dns_packet)
    };

    transaction_id_t transaction_id = dns_get_transaction_id(&req);

    TEST_ASSERT_EQUAL(dns_packet_transaction_id, transaction_id);
}

TEST_CASE("Get domain", "[dns]")
{
    const msg_t req = { 
        .buf = (uint8_t *)dns_packet, 
        .len = sizeof(dns_packet) 
    };
    
    domain_t domain = dns_get_domain(&req);

    TEST_ASSERT(strcmp(domain, dns_packet_domain) == 0);
}


TEST_CASE("Block domain", "[dns]")
{ 
    dns_server_t dns = dns_server_init();
    dns_domain_block(dns, dns_packet_domain);

    TEST_ASSERT(dns_domain_is_blocked(dns, dns_packet_domain));
    dns_server_free(dns);
}

TEST_CASE("Unblock domain", "[dns]")
{ 
    dns_server_t dns = dns_server_init();
    
    dns_domain_block(dns, dns_packet_domain);
    dns_domain_unblock(dns, dns_packet_domain);
    
    TEST_ASSERT(!dns_domain_is_blocked(dns, dns_packet_domain));
    dns_server_free(dns);
}

TEST_CASE("Process blocked domain", "[dns]")
{ 
    dns_server_t dns = dns_server_init();
    const msg_t req = { 
        .buf = (uint8_t *)dns_packet,
        .len = sizeof(dns_packet) 
    };

    dns_domain_block(dns, dns_packet_domain);
    dns_result_t result = dns_process(dns, &req, NULL);

    TEST_ASSERT_EQUAL(DNS_RESULT_BLOCKED, result);
    dns_server_free(dns);
}

TEST_CASE("Process non-blocked domain", "[dns]")
{ 
    dns_server_t dns = dns_server_init();
    const msg_t req = { 
        .buf = (uint8_t *)dns_packet, 
        .len = sizeof(dns_packet) 
    };
    dns_result_t result = dns_process(dns, &req, NULL);

    TEST_ASSERT_EQUAL(DNS_RESULT_OK, result);
    dns_server_free(dns);
}

TEST_CASE("Process invalid packet", "[dns]")
{ 
    dns_server_t dns = dns_server_init();
    const msg_t req = { 
        .buf = (uint8_t *)dns_invalid_packet, 
        .len = sizeof(dns_invalid_packet) 
    };
    dns_result_t result = dns_process(dns, &req, NULL);

    TEST_ASSERT_EQUAL(DNS_RESULT_INVALID_ARG, result);
    dns_server_free(dns);
}