#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/event_groups.h>
#include <string.h>
#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_mac.h"
#include "lwip/lwip_napt.h"
#include "esp_log.h"
#include "esp_err.h"
#include "app_context.h"
#include "dns_server_task.h"
#include "web_server.h"
#include "storage.h"

#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT BIT1

#define ROUTER_ESP_WIFI_AP_SSID CONFIG_ESP_WIFI_AP_SSID
#define ROUTER_ESP_WIFI_AP_PASSWORD CONFIG_ESP_WIFI_AP_PASSWORD
#define ROUTER_ESP_WIFI_AP_MAX_CONNECTION CONFIG_ESP_WIFI_MAX_CONNECTION

#define ROUTER_ESP_WIFI_STA_SSID CONFIG_ESP_WIFI_REMOTE_AP_SSID
#define ROUTER_ESP_WIFI_STA_PASSWORD CONFIG_ESP_WIFI_REMOTE_AP_PASSWORD

static const char *TAG = "Router";

static EventGroupHandle_t wifi_event_group;
static esp_netif_t *sta;
static esp_netif_t *ap;

app_context_t app_ctx = {
    .stop = false,
};

void app_context_init() { // TODO
      esp_netif_dns_info_t dns;
    esp_netif_get_dns_info(sta, ESP_NETIF_DNS_MAIN, &dns);

    app_ctx.stop = false;
    app_ctx.ip = dns.ip.u_addr.ip4;
}

static void wifi_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT) {
        switch (event_id) {
            case WIFI_EVENT_AP_START:
                ESP_LOGI(TAG, "SoftAP started");
                router_web_server_start();
                break;
            case WIFI_EVENT_AP_STACONNECTED:
                wifi_event_ap_staconnected_t *event_staconnected = (wifi_event_ap_staconnected_t *)event_data;
                ESP_LOGI(TAG, "Station " MACSTR" joined, AID=%d\n", MAC2STR(event_staconnected->mac), event_staconnected->aid);
                storage_new_device_record(NULL, event_staconnected->mac, 0);
                break;
            case WIFI_EVENT_AP_STADISCONNECTED:
                wifi_event_ap_stadisconnected_t *event_stadisconnected = (wifi_event_ap_stadisconnected_t *)event_data;
                ESP_LOGI(TAG, "Station "MACSTR" left, AID=%d, reason:%d\n", MAC2STR(event_stadisconnected->mac), event_stadisconnected->aid, event_stadisconnected->reason);
                storage_remove_device_record(event_stadisconnected->mac);
                break;
            case WIFI_EVENT_STA_START:
                esp_wifi_connect();
                ESP_LOGI(TAG, "Station started");
                break;
            case WIFI_EVENT_STA_STOP:
                ESP_LOGI(TAG, "Station stopped");
                break;
        }
    } else if (event_base == IP_EVENT) {
        switch(event_id) {
            case IP_EVENT_STA_GOT_IP:
                ip_event_got_ip_t *event_got_ip = (ip_event_got_ip_t *)event_data;
                ESP_LOGI(TAG, "Got IP "IPSTR, IP2STR(&event_got_ip->ip_info.ip));
                xEventGroupSetBits(wifi_event_group, WIFI_CONNECTED_BIT);
                break;
            case IP_EVENT_ASSIGNED_IP_TO_CLIENT:
                ip_event_assigned_ip_to_client_t *event_assigned_ip = (ip_event_assigned_ip_to_client_t *)event_data;
                ESP_LOGI(TAG, "Assigned IP "IPSTR" to client "MACSTR, IP2STR(&event_assigned_ip->ip), MAC2STR(event_assigned_ip->mac));
                storage_update_device_record(event_assigned_ip->mac, event_assigned_ip->hostname, event_assigned_ip->ip.addr);
                break;
        }
    }
}

static esp_netif_t * wifi_init_softap()
{
    wifi_config_t wifi_config = {
        .ap = {
            .ssid = ROUTER_ESP_WIFI_AP_SSID,
            .ssid_len = strlen(ROUTER_ESP_WIFI_AP_SSID),
            .password = ROUTER_ESP_WIFI_AP_PASSWORD,
            .max_connection = ROUTER_ESP_WIFI_AP_MAX_CONNECTION,
            .authmode = WIFI_AUTH_WPA2_PSK,
        },
    };
    esp_netif_t *e = esp_netif_create_default_wifi_ap();
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &wifi_config));

    return e;
}

static esp_netif_t * wifi_init_sta()
{
    wifi_config_t wifi_config = {
        .sta = {
            .ssid = ROUTER_ESP_WIFI_STA_SSID,
            .password = ROUTER_ESP_WIFI_STA_PASSWORD,
            .scan_method = WIFI_ALL_CHANNEL_SCAN,
        },
    };
    esp_netif_t *e = esp_netif_create_default_wifi_sta();
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));

    return e;
}

static void wifi_start()
{
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
   
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));
   
    sta = wifi_init_sta();
    ap = wifi_init_softap();
   
    ESP_ERROR_CHECK(esp_wifi_start());
}

void softap_set_dns_addr()
{
    esp_netif_dns_info_t dns;
    esp_netif_get_dns_info(sta, ESP_NETIF_DNS_MAIN, &dns);
    uint8_t dhcps_offer_option = 0x02;
    ESP_ERROR_CHECK_WITHOUT_ABORT(esp_netif_dhcps_stop(ap));
    ESP_ERROR_CHECK(esp_netif_dhcps_option(ap, ESP_NETIF_OP_SET, ESP_NETIF_DOMAIN_NAME_SERVER, &dhcps_offer_option, sizeof(dhcps_offer_option)));
    ESP_ERROR_CHECK(esp_netif_set_dns_info(ap, ESP_NETIF_DNS_MAIN, &dns));
    ESP_ERROR_CHECK_WITHOUT_ABORT(esp_netif_dhcps_start(ap));
}

void app_main(void)
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    storage_init();

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    wifi_event_group = xEventGroupCreate();
    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL, NULL));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL, NULL));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, IP_EVENT_ASSIGNED_IP_TO_CLIENT, &wifi_event_handler, NULL, NULL));

    wifi_start();

    EventBits_t bits = xEventGroupWaitBits(wifi_event_group, WIFI_CONNECTED_BIT | WIFI_FAIL_BIT,
    pdFALSE, pdFALSE, portMAX_DELAY);

    if (bits & WIFI_CONNECTED_BIT) {
     //   softap_set_dns_addr();
        esp_netif_set_default_netif(sta);
        if (esp_netif_napt_enable(ap) != ESP_OK) {
            ESP_LOGE(TAG, "NAPT is not enabled");
        }
        app_context_init();
        if (router_dns_server_start(&app_ctx) != ESP_OK) {
            ESP_LOGE(TAG, "Failed to start DNS server");
        }
    }
}
