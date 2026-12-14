#pragma once

#include "esp_err.h"
#include "iterator.h"

esp_err_t storage_init_device_list(void);

esp_err_t storage_new_device_record(const char *name, uint8_t mac[6], uint32_t ip);
esp_err_t storage_remove_device_record(uint8_t mac[6]);
esp_err_t storage_update_device_record(uint8_t mac[6], const char *name, uint32_t ip);
esp_err_t storage_update_device_record_name(uint8_t mac[6], const char *name);
esp_err_t storage_update_device_record_ip(uint8_t mac[6], uint32_t ip);

esp_err_t storage_get_next_device(storage_iter_t *iter, char *name, uint8_t mac[6], uint8_t ip[4]);
