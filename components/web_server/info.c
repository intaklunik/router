#include <stdio.h>
#include "string.h"
#include "proto/info.pb.h"
#include "pb_encode.h"
#include "pb_decode.h"
#include "esp_log.h"
#include "info.h"


static const char *TAG = "Info";

static TableDevices tDevices = TableDevices_init_zero;
static TableBlacklistDNS tBlacklistDNS = TableBlacklistDNS_init_zero;
static TableStaticDNS tStaticDNS = TableStaticDNS_init_zero;
static TableStaticIP tStaticIP = TableStaticIP_init_zero;

static inline esp_err_t info_get_table(uint8_t *buffer, size_t *buflen, size_t table_size, const pb_msgdesc_t *fields, const void *table) {
    pb_ostream_t stream = pb_ostream_from_buffer(buffer, table_size);
    if (!pb_encode(&stream, fields, table)) {
        ESP_LOGE(TAG, "get_table_devices: encoding error");
        return ESP_FAIL;
    }
    *buflen = stream.bytes_written;

    return ESP_OK;
}

esp_err_t info_get_table_devices(uint8_t *buffer, size_t *buflen) {
    return info_get_table(buffer, buflen, TableDevices_size, TableDevices_fields, &tDevices);
}

esp_err_t info_get_table_static_ip(uint8_t *buffer, size_t *buflen) {   
    return info_get_table(buffer, buflen, TableStaticIP_size, TableStaticIP_fields, &tStaticIP);
}

esp_err_t info_get_table_static_dns(uint8_t *buffer, size_t *buflen) {
    return info_get_table(buffer, buflen, TableStaticDNS_size, TableStaticDNS_fields, &tStaticDNS);
}

esp_err_t info_get_table_blacklist_dns(uint8_t *buffer, size_t *buflen) {
    return info_get_table(buffer, buflen, TableBlacklistDNS_size, TableBlacklistDNS_fields, &tBlacklistDNS);
}

static inline TableDevices_Device * info_get_device(uint8_t mac[6]) {
    for (int i = 0; i < tDevices.devices_count; ++i) {
        if (memcmp(tDevices.devices[i].mac, mac, 6) == 0) {
            return &tDevices.devices[i];
        }
    }

    ESP_LOGE(TAG, "Device not found");
    return NULL;
}

esp_err_t info_new_device_record(const char *name, uint8_t mac[6], uint32_t ip) {
    TableDevices_Device *record = &tDevices.devices[tDevices.devices_count];
    
    if (name) {
        strncpy(record->name, name, sizeof(record->name));
    }

    memcpy(record->mac, mac, 6); // TODO
    memcpy(record->ip4, &ip, sizeof(ip));

    ++tDevices.devices_count;

    return ESP_OK;
}

esp_err_t info_update_device_record(uint8_t mac[6], const char *name, uint32_t ip) {
    TableDevices_Device *device = info_get_device(mac);
    if (device == NULL) {
        return ESP_ERR_INVALID_MAC;
    }
    if (name) {
        strncpy(device->name, name, sizeof(device->name));
    }
    memcpy(device->ip4, &ip, sizeof(ip));

    return ESP_OK;
}

esp_err_t info_update_device_record_name(uint8_t mac[6], const char *name) {
    TableDevices_Device *device = info_get_device(mac);
    if (device == NULL) {
        return ESP_ERR_INVALID_MAC;
    }
    if (name) {
        strncpy(device->name, name, sizeof(device->name));
    }

    return ESP_OK;
}

esp_err_t info_update_device_record_ip(uint8_t mac[6], uint32_t ip) {
    TableDevices_Device *device = info_get_device(mac);
    if (device == NULL) {
        return ESP_ERR_INVALID_MAC;
    }
    memcpy(device->ip4, &ip, sizeof(ip));
    return ESP_OK;
}

esp_err_t info_new_static_ip_record(uint8_t *buffer) {
    StaticIPRecord *record = &tStaticIP.records[tStaticIP.records_count];
    pb_istream_t stream = pb_istream_from_buffer(buffer, StaticIPRecord_size);
    bool status = pb_decode(&stream, StaticIPRecord_fields, record);
    if (!status) {
        ESP_LOGE(TAG, "new_static_ip_record: decoding error");
        return ESP_FAIL;
    }
    ++tStaticIP.records_count;

    return ESP_OK;
}

esp_err_t info_new_static_dns_record(uint8_t *buffer) {
    StaticDNSRecord *record = &tStaticDNS.records[tStaticDNS.records_count];
    pb_istream_t stream = pb_istream_from_buffer(buffer, StaticDNSRecord_size);
    bool status = pb_decode(&stream, StaticDNSRecord_fields, record);
    if (!status) {
        ESP_LOGE(TAG, "new_static_dns_record: decoding error");
        return ESP_FAIL;
    }
    ++tStaticDNS.records_count;

    return ESP_OK;
}

esp_err_t info_new_blacklist_dns_record(uint8_t *buffer) {
    BlacklistDNSRecord *record = &tBlacklistDNS.records[tBlacklistDNS.records_count];
    pb_istream_t stream = pb_istream_from_buffer(buffer, BlacklistDNSRecord_size);
    bool status = pb_decode(&stream, BlacklistDNSRecord_fields, record);
    if (!status) {
        ESP_LOGE(TAG, "new_blacklist_dns_record: decoding error");
        return ESP_FAIL;
    }
    ++tBlacklistDNS.records_count;

    return ESP_OK;
}

esp_err_t info_get_static_dns_record(const char *name, uint32_t *ip) {
    for (int i = 0; i < tStaticDNS.records_count; ++i) {
        if (strcmp(name, tStaticDNS.records[i].domain)) {
            memcpy(ip, tStaticDNS.records[i].ip4, 4);
            return ESP_OK;
        }
    }

    return ESP_ERR_NOT_FOUND;
}

esp_err_t info_get_blacklist_dns_record(const char *name) {
    for (int i = 0; i < tBlacklistDNS.records_count; ++i) {
        if (strcmp(name, tBlacklistDNS.records[i].domain)) {
            return ESP_OK;
        }
    }

    return ESP_ERR_NOT_FOUND;
}
