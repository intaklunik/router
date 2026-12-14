#include "string.h"
#include "domain_info.h"
#include "stdint.h"

#define DOMAIN_TABLE_SIZE 10
#define DOMAIN_MAX_LEN 253

typedef struct domain {
    char name[DOMAIN_MAX_LEN + 1];
    bool is_valid;
} domain_t;


static domain_t domain_table[DOMAIN_TABLE_SIZE];

static domain_t * storage_get_domain(const char *domain) {
    for (int i = 0; i < DOMAIN_TABLE_SIZE; ++i) {
        if (domain_table[i].is_valid) {
            if (strcmp(domain_table[i].name, domain) == 0) {
                return &domain_table[i];
            }
        }
    }

    return NULL;
}

static domain_t * storage_get_free_domain() {
    for (int i = 0; i < DOMAIN_TABLE_SIZE; ++i) {
        if (!domain_table[i].is_valid)
            return &domain_table[i];
    }

    return NULL;
}


esp_err_t storage_init_domain_list(void) {
    for (int i = 0; i < DOMAIN_TABLE_SIZE; ++i) {
        domain_table[i].is_valid = false;
    }

    return ESP_OK;
}


esp_err_t storage_new_domain_record(const char *domain) {
    domain_t *record = storage_get_free_domain();
    if (!record) {
        return ESP_ERR_NO_MEM;
    }

    strlcpy(record->name, domain, DOMAIN_MAX_LEN);
    record->is_valid = true;

    return ESP_OK;
}

esp_err_t storage_remove_domain_record(const char *domain) {
    domain_t *record = storage_get_domain(domain);
    if (!record) {
        return ESP_ERR_NOT_FOUND;
    }

    record->is_valid = false;

    return ESP_OK;
}   

bool storage_find_domain(const char *domain) {
    for (int i = 0; i < DOMAIN_TABLE_SIZE; ++i) {
        if (strcmp(domain_table[i].name, domain) == 0)
            return true;
    }

    return false;
}

static domain_t * _storage_get_next_domain(storage_iter_t *iter) {
    ++iter->index;
    if (iter->index < 0)
        iter->index = 0;
    else if (iter->index >= DOMAIN_TABLE_SIZE) 
        return NULL;
    
    for (size_t index = iter->index; index < DOMAIN_TABLE_SIZE; ++index) {
        if (domain_table[index].is_valid) {
            iter->index = index;
            return &domain_table[index];
        }
    }

    return NULL;
}

esp_err_t storage_get_next_domain(storage_iter_t *iter, char *name) {
    domain_t *domain = _storage_get_next_domain(iter);
    if (!domain) {
        return ESP_ERR_NOT_FOUND;
    }

    strlcpy(name, domain->name, DOMAIN_MAX_LEN);

    return ESP_OK;
}