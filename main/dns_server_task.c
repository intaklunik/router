#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_netif_ip_addr.h"
#include "esp_log.h"
#include "pending_request.h"
#include "dns_server_task.h"

#define DNS_PORT 53
#define DNS_UDP_PACKET_SIZE 512

static const char *TAG = "DNS Server";

struct args {
    app_context_t *ctx;
    esp_ip_addr_t ip;
};

static void dns_server_task(void *args) {
    struct args *a = (struct args *)args;
    app_context_t *ctx = a->ctx;
    dns_server_t server = ctx->server;
    esp_ip_addr_t ip = a->ip;
    int err;
    int sock;
    struct sockaddr_in dest_addr = {
        .sin_addr.s_addr = htonl(INADDR_ANY),
        .sin_family = AF_INET,
        .sin_port = htons(DNS_PORT),
    };

    sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_IP);
    err = bind(sock, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
    if (err) {
        ESP_LOGE(TAG, "Bind failed");
    }

    struct sockaddr_in request_addr;
    socklen_t slen = sizeof(request_addr);
    struct sockaddr_in response_addr;
    struct sockaddr_in forward_addr = {
        .sin_addr.s_addr = ip.u_addr.ip4.addr,
        .sin_family = AF_INET,
        .sin_port = htons(DNS_PORT),
    };

    msg_t request = {
        .buf = (uint8_t[DNS_UDP_PACKET_SIZE]){0},
        .len = 0,
    };
    msg_t response;
    dns_result_t dns_result;

    while (!ctx->stop) {
        request.len = recvfrom(sock, request.buf, DNS_UDP_PACKET_SIZE, 0, (struct sockaddr *)&request_addr, &slen);
        if (request_addr.sin_addr.s_addr == forward_addr.sin_addr.s_addr) {
            //send response back and remove from connections table
            router_remove_pending_request(&request, &response_addr);
            sendto(sock, request.buf, request.len, 0, (struct sockaddr *)&response_addr, sizeof(response_addr)); 
        } else {
            dns_result = dns_process(server, &request, &response);
            switch (dns_result) {
                case DNS_RESULT_OK: // move forward
                    router_add_pending_request(&request, &request_addr);
                    sendto(sock, request.buf, request.len, 0, (struct sockaddr *)&forward_addr, sizeof(forward_addr));
                    break;
                case DNS_RESULT_BLOCKED: // send blocked response back
                    sendto(sock, response.buf, response.len, 0, (struct sockaddr *)&request_addr, sizeof(request_addr));
                    break;
                case DNS_RESULT_ERR:
                    ESP_LOGE(TAG, "DNS processing error");
                    break;
                case DNS_RESULT_INVALID_ARG:
                    ESP_LOGE(TAG, "Invalid argument in DNS processing");
                    break;
                case DNS_RESULT_NOT_FOUND: // TODO
                    ESP_LOGE(TAG, "DNS record not found");
                    break;
                default:
                    ESP_LOGE(TAG, "Unknown DNS result");
                    break;
            }
        }
    }

    shutdown(sock, 0);
    close(sock);

    vTaskDelete(NULL);
}

esp_err_t router_dns_server_start(app_context_t *ctx, esp_ip_addr_t ip) {
    BaseType_t err = xTaskCreate(dns_server_task, "dns_server", 4096, ctx, 5, NULL);

    return err == pdPASS ? ESP_OK : ESP_FAIL;
}

void router_dns_server_stop(app_context_t *ctx) {
    ctx->stop = true;
}
