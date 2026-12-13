#include "string.h"
#include "esp_log.h"
#include "device_info.h"

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 32

static const char *TAG = "Storage Device";

typedef struct Device { 
    char name[DEVICE_NAME_LENGTH];
    uint8_t mac[6];
    uint32_t ip4;
    bool is_valid;
} device_t;

device_t devices[MAX_DEVICES]; // TODO: Add lock?

static inline esp_err_t device_set_name(device_t *device, const char *name) {
    if (!name) {
        ESP_LOGE(TAG, "Device name is NULL");
        return ESP_ERR_INVALID_ARG;
    }

    strlcpy(device->name, name, DEVICE_NAME_LENGTH);

    return ESP_OK;
}

static inline esp_err_t device_set_mac(device_t *device, uint8_t mac[6]) {
    memcpy(device->mac, mac, 6);

    return ESP_OK;
}

static inline esp_err_t device_set_ip4(device_t *device, uint32_t ip) {
    device->ip4 = ip;

    return ESP_OK;
}

esp_err_t storage_init_device_list(void) {
    for (int i = 0; i < MAX_DEVICES; ++i) {
        devices[i].is_valid = false;
    }

    return ESP_OK;
}

static device_t * storage_get_device(uint8_t mac[6]) {
    int index = 0;

    while (index < MAX_DEVICES) {
        if (devices[index].is_valid) {
            if (memcmp(devices[index].mac, mac, 6) == 0) {
                return &devices[index];
            }
        }
        ++index;
    }

   // ESP_LOGE(TAG, "Can't find device %s", MAC2STR(mac));

    return NULL;
}

static device_t * storage_get_free_device() {
    int index = 0;
    
    while (index < MAX_DEVICES) {
        if (!devices[index].is_valid)
            return &devices[index];
        ++index;
    }

    ESP_LOGI(TAG, "Device storage is full");

    return NULL;
}

esp_err_t storage_new_device_record(const char *name, uint8_t mac[6], uint32_t ip) {
    device_t *device = storage_get_free_device();
    if (!device) {
        return ESP_ERR_NO_MEM;
    }
    
    device_set_name(device, name);
    device_set_mac(device, mac);
    device_set_ip4(device, ip);

    device->is_valid = true;

    return ESP_OK;
}

esp_err_t storage_remove_device_record(uint8_t mac[6]) {
    device_t *device = storage_get_device(mac);
    
    if (!device) {
        return ESP_ERR_INVALID_ARG;
    }
    
    device->is_valid = false;

    return ESP_OK;
}

esp_err_t storage_update_device_record(uint8_t mac[6], const char *name, uint32_t ip) {
    device_t *device = storage_get_device(mac);

    if (!device) {
        return ESP_ERR_INVALID_ARG;
    }

    device_set_name(device, name);
    device_set_ip4(device, ip);

    return ESP_OK;
}

esp_err_t storage_update_device_record_name(uint8_t mac[6], const char *name) {
    device_t *device = storage_get_device(mac);

    if (!device) {
        return ESP_ERR_INVALID_ARG;
    }

    return device_set_name(device, name);
}

esp_err_t storage_update_device_record_ip(uint8_t mac[6], uint32_t ip) {
    device_t *device = storage_get_device(mac);

    if (!device) {
        return ESP_ERR_INVALID_ARG;
    }

    return device_set_ip4(device, ip);
}

storage_device_iter_t storage_get_device_list_iter() {
    storage_device_iter_t iter = { .index = -1 };

    return iter;
}

static device_t * _storage_get_next_device(storage_device_iter_t *iter) {
    ++iter->index;
    if (iter->index < 0)
        iter->index = 0;
    else if (iter->index >= MAX_DEVICES) 
        return NULL;
    
    for (size_t index = iter->index; index < MAX_DEVICES; ++index) {
        if (devices[index].is_valid) {
            iter->index = index;
            return &devices[index];
        }
    }

    return NULL;
}

esp_err_t storage_get_next_device(storage_device_iter_t *iter, char *name, uint8_t mac[6], uint8_t ip[4]) {
    device_t *device = _storage_get_next_device(iter);
    if (!device) {
        return ESP_ERR_NOT_FOUND;
    }

    memcpy(name, device->name, 32);
    memcpy(mac, device->mac, 6);
    memcpy(ip, &device->ip4, 4);

    return ESP_OK;
}
