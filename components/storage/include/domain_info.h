#pragma once

#include "esp_err.h"

typedef struct storage_domain_iter { // TODO
    int32_t index;
} storage_domain_iter_t;

esp_err_t storage_init_domain_list(void);

esp_err_t storage_new_domain_record(const char *domain);
esp_err_t storage_remove_domain_record(const char *domain);
bool storage_find_domain(const char *domain);

storage_domain_iter_t storage_get_domain_list_iter();
esp_err_t storage_get_next_domain(storage_domain_iter_t *iter, char *name);