
idf_component_register(
    SRCS "main.c" 
    REQUIRES freertos "esp_http_server" "nvs_flash" "esp_netif" esp_wifi  lwip
)
