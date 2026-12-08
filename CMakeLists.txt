cmake_minimum_required(VERSION 3.10)

project(qr_code)

set(APP_SRC src/main.cpp)

add_executable(qr_code ${APP_SRC})

install(TARGETS qr_code RUNTIME DESTINATION bin)
