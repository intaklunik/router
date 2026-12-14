
idf_component_register(
    SRCS "server.c" "pending_request.c"
    INCLUDE_DIRS "include" "."
    REQUIRES storage lwip
)
