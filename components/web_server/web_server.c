#include "esp_http_server.h"
#include "web_server.h"
#include "esp_err.h"
#include "esp_log.h"
#include "info.h"
#include "info.pb.h"


static const char *TAG = "Web Server";

extern const char index_html_start[] asm("_binary_index_html_start");
extern const char index_html_end[] asm("_binary_index_html_end");

extern const char style_css_start[] asm("_binary_style_css_start");
extern const char style_css_end[] asm("_binary_style_css_end");

extern const char bundle_js_gz_start[] asm("_binary_bundle_js_gz_start");
extern const char bundle_js_gz_end[] asm("_binary_bundle_js_gz_end");


static uint8_t server_buffer[INFO_PB_H_MAX_SIZE];


static esp_err_t table_get_handler(httpd_req_t *req, get_table_t get_table) {
    size_t buflen = 0;
    
    if (get_table(server_buffer, &buflen) == ESP_OK) {
        httpd_resp_set_type(req, "application/protobuf");
        return httpd_resp_send(req, (const char *)server_buffer, buflen);
    }

    httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, NULL);

    return ESP_ERR_HTTPD_INVALID_REQ;
}

static esp_err_t tableDevices_get_handler(httpd_req_t *req)
{
    return table_get_handler(req, info_get_table_devices);
}

static esp_err_t tableStaticIP_get_handler(httpd_req_t *req)
{
    return table_get_handler(req, info_get_table_static_ip);
}

static esp_err_t tableStaticDNS_get_handler(httpd_req_t *req)
{
    return table_get_handler(req, info_get_table_static_dns);
}

static esp_err_t tableBlacklistDNS_get_handler(httpd_req_t *req)
{
    return table_get_handler(req, info_get_table_blacklist_dns);
}

static esp_err_t new_record_handler(httpd_req_t *req, add_new_record_t add_new_record) {
    int received = 0;

    if (req->content_len == 0 || req->content_len > INFO_PB_H_MAX_SIZE) {
        ESP_LOGE(TAG, "Wrong content length");
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, NULL);
        goto invalid_request;
    }

    received = httpd_req_recv(req, (char *)(server_buffer), INFO_PB_H_MAX_SIZE);
    if (received < 0)
        goto invalid_request;

    if (add_new_record(server_buffer, received) != 0) {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, NULL);
        goto invalid_request;
    }

    return ESP_OK;

invalid_request:
    return ESP_ERR_HTTPD_INVALID_REQ;
}

static esp_err_t tableBlacklistDNS_post_handler(httpd_req_t *req) {
    return new_record_handler(req, info_new_blacklist_dns_record);
}

static esp_err_t html_get_handler(httpd_req_t *req) {
    size_t len = index_html_end - index_html_start;
    httpd_resp_set_type(req, "text/html");
    httpd_resp_send(req, index_html_start, len);

    return ESP_OK;
}

static esp_err_t css_get_handler(httpd_req_t *req) {
    size_t len = style_css_end - style_css_start;
    httpd_resp_set_type(req, "text/css");
    httpd_resp_send(req, style_css_start, len);

    return ESP_OK;
}

static esp_err_t js_get_handler(httpd_req_t *req) {
    size_t len = bundle_js_gz_end - bundle_js_gz_start;
    httpd_resp_set_type(req, "text/javascript");
    httpd_resp_set_hdr(req, "Content-Encoding", "gzip");
    httpd_resp_send(req, bundle_js_gz_start, len);

    return ESP_OK;
}

static const httpd_uri_t html_uri = {
    .uri = "/",
    .method = HTTP_GET,
    .handler = html_get_handler,
};

static const httpd_uri_t css_uri = {
    .uri = "/css/style.css",
    .method = HTTP_GET,
    .handler = css_get_handler,
};

static const httpd_uri_t js_uri = {
    .uri = "/js/bundle.js",
    .method = HTTP_GET,
    .handler = js_get_handler,
};

static const httpd_uri_t tableDevices_get_uri = {
    .uri = "/tableDevices",
    .method = HTTP_GET,
    .handler = tableDevices_get_handler,
};

static const httpd_uri_t tableStaticIP_get_uri = {
    .uri = "/tableStaticIP",
    .method = HTTP_GET,
    .handler = tableStaticIP_get_handler,
};

static const httpd_uri_t tableStaticDNS_get_uri = {
    .uri = "/tableStaticDNS",
    .method = HTTP_GET,
    .handler = tableStaticDNS_get_handler,
};

static const httpd_uri_t tableBlacklistDNS_get_uri = {
    .uri = "/tableBlacklistDNS",
    .method = HTTP_GET,
    .handler = tableBlacklistDNS_get_handler,
};

static const httpd_uri_t tableBlacklistDNS_post_uri = {
    .uri = "/tableBlacklistDNS",
    .method = HTTP_POST,
    .handler = tableBlacklistDNS_post_handler,
};

esp_err_t router_web_server_start() {    
    esp_err_t err;
    static httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();

    err = httpd_start(&server, &config); 
    if (err == ESP_OK) {
        httpd_register_uri_handler(server, &html_uri);
        httpd_register_uri_handler(server, &css_uri);
        httpd_register_uri_handler(server, &js_uri);

        httpd_register_uri_handler(server, &tableDevices_get_uri);
        httpd_register_uri_handler(server, &tableStaticIP_get_uri);
        httpd_register_uri_handler(server, &tableStaticDNS_get_uri);
        httpd_register_uri_handler(server, &tableBlacklistDNS_get_uri);

        httpd_register_uri_handler(server, &tableBlacklistDNS_post_uri);
    } 

    return err;
}