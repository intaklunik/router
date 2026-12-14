#include "storage.h"

esp_err_t storage_init(void) {
    storage_init_device_list();
    storage_init_domain_list();

    return ESP_OK;
}
