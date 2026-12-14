
idf_component_register(
    SRCS "main.c" "dns_server_task.c"
    PRIV_INCLUDE_DIRS "."
    REQUIRES freertos dns web_server storage "esp_http_server" "nvs_flash" "esp_netif" esp_wifi  lwip
)
