#include <stdio.h>
#include "string.h"
#include "info.pb.h"
#include "pb_encode.h"
#include "pb_decode.h"
#include "esp_log.h"
#include "info.h"
#include "storage.h"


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
    storage_device_iter_t iter = storage_get_device_list_iter();
    TableDevices_Device *record;
    int i = 0;

    for (i = 0; i < TableDevices_size; ++i) {
        record = &tDevices.devices[i];
        if (storage_get_next_device(&iter, record->name, record->mac, record->ip4) != ESP_OK) {
            break;
        }
    }
    tDevices.devices_count = i;
    
    return info_get_table(buffer, buflen, TableDevices_size, TableDevices_fields, &tDevices);
}

esp_err_t info_get_table_static_ip(uint8_t *buffer, size_t *buflen) {   
    return info_get_table(buffer, buflen, TableStaticIP_size, TableStaticIP_fields, &tStaticIP);
}

esp_err_t info_get_table_static_dns(uint8_t *buffer, size_t *buflen) {
    return info_get_table(buffer, buflen, TableStaticDNS_size, TableStaticDNS_fields, &tStaticDNS);
}

esp_err_t info_get_table_blacklist_dns(uint8_t *buffer, size_t *buflen) {
    storage_domain_iter_t iter = storage_get_domain_list_iter();
    BlacklistDNSRecord *record;
    int i = 0;

    for (i = 0; i < TableBlacklistDNS_size; ++i) {
        record = &tBlacklistDNS.records[i];
        if (storage_get_next_domain(&iter, record->domain) != ESP_OK) {
            break;
        }
    }
    tBlacklistDNS.records_count = i;
    return info_get_table(buffer, buflen, TableBlacklistDNS_size, TableBlacklistDNS_fields, &tBlacklistDNS);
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

esp_err_t info_new_blacklist_dns_record(uint8_t *buffer, size_t len) {
    BlacklistDNSRecord *record = &tBlacklistDNS.records[0];
    pb_istream_t stream = pb_istream_from_buffer(buffer, len);
    bool status = pb_decode(&stream, BlacklistDNSRecord_fields, record);
    if (!status) {
        ESP_LOGE(TAG, "new_blacklist_dns_record: decoding error");
        return ESP_FAIL;
    }

    return storage_new_domain_record(record->domain);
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
