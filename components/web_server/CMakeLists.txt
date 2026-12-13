set(PROJECT_PYTHON "${CMAKE_SOURCE_DIR}/.venv/bin/python")

set(GENERATED_DIR "${CMAKE_BINARY_DIR}/generated")
set(INFO_PB_DIR "${GENERATED_DIR}/proto")
set(BUNDLE_DIR "${GENERATED_DIR}/web")

file(MAKE_DIRECTORY "${INFO_PB_DIR}")
file(MAKE_DIRECTORY "${BUNDLE_DIR}")

set(PROTO_DIR ${COMPONENT_DIR}/proto)
set(PROTO_FILE ${PROTO_DIR}/info.proto)
set(PROTO_OPTIONS ${PROTO_DIR}/info.options)

set(INFO_PB_HDR ${INFO_PB_DIR}/info.pb.h)
set(INFO_PB_SRC ${INFO_PB_DIR}/info.pb.c)

set(JS_DIR ${COMPONENT_DIR}/web/js)
set(JS_SCRIPT ${JS_DIR}/script.js)

set(JS_PROTO ${BUNDLE_DIR}/info_pb.js)
set(JS_BUNDLE ${BUNDLE_DIR}/bundle.js)
set(JS_BUNDLE_GZ ${BUNDLE_DIR}/bundle.js.gz)

idf_component_register(
    SRCS "web_server.c" ${INFO_PB_SRC} "info.c"
    INCLUDE_DIRS "include" ${INFO_PB_DIR}
    REQUIRES nanopb storage "esp_http_server"
    EMBED_FILES "web/index.html" "web/css/style.css" ${JS_BUNDLE_GZ}
)

execute_process(
    COMMAND ${PROJECT_PYTHON} -c "import nanopb, os; print(os.path.dirname(nanopb.__file__))"
    OUTPUT_VARIABLE NANOPB_DIR
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

add_custom_command(
    OUTPUT ${INFO_PB_SRC} ${INFO_PB_HDR}
    COMMAND protoc --nanopb_out=${INFO_PB_DIR}
    --plugin=protoc-gen-nanopb=${NANOPB_DIR}/generator/protoc-gen-nanopb
    --nanopb_opt=-f,${PROTO_OPTIONS}
    -I${NANOPB_DIR}/generator/proto
    -I${PROTO_DIR}
    ${PROTO_FILE}
    DEPENDS ${PROTO_FILE} ${PROTO_OPTIONS}
    VERBATIM
)

add_custom_command(
    OUTPUT ${JS_PROTO}
    COMMAND protoc
    -I${PROTO_DIR}
    --js_out=import_style=commonjs,binary:${BUNDLE_DIR} 
    ${PROTO_FILE}
    DEPENDS ${PROTO_FILE}
    VERBATIM
)

add_custom_command(
    OUTPUT ${JS_BUNDLE_GZ}
    COMMAND npx esbuild ${JS_SCRIPT} 
    --bundle 
    --platform=browser 
    --format=iife 
    --alias:info_pb=${JS_PROTO}
    --minify 
    --outfile=${JS_BUNDLE}
    COMMAND gzip -kf ${JS_BUNDLE}
    DEPENDS ${JS_SCRIPT} ${JS_PROTO}
    VERBATIM
)