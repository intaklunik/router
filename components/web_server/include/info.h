#pragma once

#include <stdint.h>
#include <stddef.h>
#include "esp_err.h"

typedef esp_err_t (*get_table_t)(uint8_t *buffer, size_t *buflen);
typedef esp_err_t (*add_new_record_t)(uint8_t *buffer,  size_t len);


esp_err_t info_get_table_devices(uint8_t *buffer, size_t *buflen);
esp_err_t info_get_table_static_ip(uint8_t *buffer, size_t *buflen);
esp_err_t info_get_table_static_dns(uint8_t *buffer, size_t *buflen);
esp_err_t info_get_table_blacklist_dns(uint8_t *buffer, size_t *buflen);

esp_err_t info_new_device_record(const char *name, uint8_t mac[6], uint32_t ip);
esp_err_t info_update_device_record(uint8_t mac[6], const char *name, uint32_t ip);
esp_err_t info_update_device_record_name(uint8_t mac[6], const char *name);
esp_err_t info_update_device_record_ip(uint8_t mac[6], uint32_t ip);

esp_err_t info_new_static_ip_record(uint8_t *buffer);
esp_err_t info_new_static_dns_record(uint8_t *buffer);
esp_err_t info_new_blacklist_dns_record(uint8_t *buffer, size_t len);

esp_err_t info_get_static_dns_record(const char *name, uint32_t *ip);
esp_err_t info_get_blacklist_dns_record(const char *name);