cmake_minimum_required(VERSION 3.22)

enable_language(C CXX ASM)

add_library(main-network-board STATIC
    src/main-network-board.cpp
)

target_include_directories(main-network-board PUBLIC
    include
)

target_compile_features(main-network-board PUBLIC cxx_std_17)

target_link_libraries(main-network-board PRIVATE stm32cubemx)
target_link_libraries(main-network-board PRIVATE ThreadX)
target_link_libraries(main-network-board PRIVATE NetXDuo)
target_link_libraries(main-network-board PRIVATE can-ip)
