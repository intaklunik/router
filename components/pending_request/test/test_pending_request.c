#include "unity.h"
#include "pending_request.h"

TEST_CASE("Add pending request", "[pending_request]")
{
    esp_err_t ret;
    transaction_id_t id = 0;
    msg_t req = { .buf = (uint8_t *)&id, .len = sizeof(id) };
    struct sockaddr_in addr = { 0 };

    router_init_pending_requests();
    ret = router_add_pending_request(&req, &addr);
    router_free_pending_requests();
    
    TEST_ASSERT_EQUAL(ESP_OK, ret);
}

TEST_CASE("Add pending request to full queue", "[pending_request]")
{
    esp_err_t ret;
    transaction_id_t id = 0;
    msg_t req = { .buf = (uint8_t *)&id, .len = sizeof(id) };
    struct sockaddr_in addr = { 0 };

    router_init_pending_requests();

    for (int i = 0; i < MAX_PENDING_REQUESTS; ++i) {
        ret = router_add_pending_request(&req, &addr);
    }

    ret = router_add_pending_request(&req, &addr);
    router_free_pending_requests();

    TEST_ASSERT_EQUAL(ESP_ERR_NO_MEM, ret);
}

TEST_CASE("Remove pending request", "[pending_request]")
{
    esp_err_t ret;
    transaction_id_t id = 0;
    msg_t req = { .buf = (uint8_t *)&id, .len = sizeof(id) };
    struct sockaddr_in addr = { 0 };

    router_init_pending_requests();
    router_add_pending_request(&req, &addr);
    ret = router_remove_pending_request(&req, &addr);
    router_free_pending_requests();

    TEST_ASSERT_EQUAL(ESP_OK, ret);
}

TEST_CASE("Remove invalid pending request", "[pending_request]")
{
    esp_err_t ret;
    transaction_id_t id = 0;
    msg_t req = { .buf = (uint8_t *)&id, .len = sizeof(id) };
    struct sockaddr_in addr = { 0 };

    router_init_pending_requests();
    router_add_pending_request(&req, &addr);
    id = 11;
    ret = router_remove_pending_request(&req, &addr);
    router_free_pending_requests();

    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, ret);
}

TEST_CASE("Remove pending request from empty queue", "[pending_request]")
{
    esp_err_t ret;
    transaction_id_t id = 0;
    msg_t req = { .buf = (uint8_t *)&id, .len = sizeof(id) };
    struct sockaddr_in addr = { 0 };

    router_init_pending_requests();
    ret = router_remove_pending_request(&req, &addr);
    router_free_pending_requests();

    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, ret);
}