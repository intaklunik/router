#pragma once

#include "esp_err.h"

typedef struct storage_device_iter {
    int32_t index;
} storage_device_iter_t;

esp_err_t storage_init_device_list(void);

esp_err_t storage_new_device_record(const char *name, uint8_t mac[6], uint32_t ip);
esp_err_t storage_remove_device_record(uint8_t mac[6]);
esp_err_t storage_update_device_record(uint8_t mac[6], const char *name, uint32_t ip);
esp_err_t storage_update_device_record_name(uint8_t mac[6], const char *name);
esp_err_t storage_update_device_record_ip(uint8_t mac[6], uint32_t ip);

storage_device_iter_t storage_get_device_list_iter();
esp_err_t storage_get_next_device(storage_device_iter_t *iter, char *name, uint8_t mac[6], uint8_t ip[4]);
