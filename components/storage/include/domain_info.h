#pragma once

#include "esp_err.h"
#include "iterator.h"

esp_err_t storage_init_domain_list(void);

esp_err_t storage_new_domain_record(const char *domain);
esp_err_t storage_remove_domain_record(const char *domain);
bool storage_find_domain(const char *domain);

esp_err_t storage_get_next_domain(storage_iter_t *iter, char *name);