cmake_minimum_required(VERSION 3.10)

project(qr_code)

set(APP_SRC src/main.cpp
            src/qr_generator.cpp)

add_executable(qr_code ${APP_SRC})
target_include_directories(qr_code PUBLIC ${CMAKE_CURRENT_LIST_DIR}/include/)
target_compile_features(qr_code PUBLIC cxx_std_23)

install(TARGETS qr_code RUNTIME DESTINATION bin)
