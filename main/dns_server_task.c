#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_netif_ip_addr.h"
#include "esp_log.h"
#include "lwip/sockets.h"
#include "dns_server_task.h"

#define DNS_PORT 53
#define DNS_UDP_PACKET_SIZE 512

static const char *TAG = "DNS Server";

static void dns_server_task(void *args) {
    app_context_t *ctx = (app_context_t *)args;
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
    uint8_t request_msg[DNS_UDP_PACKET_SIZE];
    ssize_t recv_len;

    while (!ctx->stop) {
        recv_len = recvfrom(sock, request_msg, DNS_UDP_PACKET_SIZE, 0, (struct sockaddr *)&request_addr, &slen);
        ESP_LOGI(TAG, "Received DNS request from %s:%d, len: %ld", inet_ntoa(request_addr.sin_addr), ntohs(request_addr.sin_port), (long)recv_len);
    }

    shutdown(sock, 0);
    close(sock);

    vTaskDelete(NULL);
}

esp_err_t router_dns_server_start(app_context_t *ctx) {
    BaseType_t err = xTaskCreate(dns_server_task, "dns_server", 4096, ctx, 5, NULL);

    return err == pdPASS ? ESP_OK : ESP_FAIL;
}

void router_dns_server_stop(app_context_t *ctx) {
    ctx->stop = true;
}
