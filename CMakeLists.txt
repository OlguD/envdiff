cmake_minimum_required(VERSION 3.14)
project(envdiff VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Header-only kütüphane hedefi
add_library(envdiff_lib INTERFACE)
target_include_directories(envdiff_lib INTERFACE 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# CLI çalıştırılabilir dosya hedefi
add_executable(envdiff src/main.cpp)
target_link_libraries(envdiff PRIVATE envdiff_lib)

# Sistem geneline kurulum ayarları (make install / cmake --install)
install(TARGETS envdiff DESTINATION bin)
install(FILES include/envdiff.hpp DESTINATION include)
