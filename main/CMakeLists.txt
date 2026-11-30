
idf_component_register(
    SRCS "pending_request.c" "main.c" "dns_server_task.c"
    PRIV_INCLUDE_DIRS "."
    REQUIRES freertos dns "esp_http_server" "nvs_flash" "esp_netif" esp_wifi  lwip
)
