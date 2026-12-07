#include "esp_http_server.h"
#include "server.h"
#include "esp_err.h"
#include "esp_log.h"


static const char *TAG = "Web Server";

extern const char index_html_start[] asm("_binary_index_html_start");
extern const char index_html_end[] asm("_binary_index_html_end");

extern const char style_css_start[] asm("_binary_style_css_start");
extern const char style_css_end[] asm("_binary_style_css_end");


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

esp_err_t router_web_server_start() {    
    esp_err_t err;
    static httpd_handle_t server = NULL;
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();

    err = httpd_start(&server, &config); 
    if (err == ESP_OK) {
        httpd_register_uri_handler(server, &html_uri);
        httpd_register_uri_handler(server, &css_uri);
    } 

    return err;
}