idf_component_register(
    SRCS "server/server.c"
    INCLUDE_DIRS "." "server"
    REQUIRES "esp_http_server"
    EMBED_FILES "web/index.html" "web/css/style.css" 
)