cmake_minimum_required(VERSION 3.10)

project(qr_code)

add_executable(qr_code main.cpp)

install(TARGETS qr_code RUNTIME DESTINATION bin)
