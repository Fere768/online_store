cmake_minimum_required(VERSION 3.16)
project(online_store LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(online_store
    src/main.cpp
    src/User.cpp
    src/Product.cpp
    src/OrderItem.cpp
    src/Order.cpp
    src/PickupPoint.cpp
    src/Store.cpp
)
target_include_directories(online_store PRIVATE src)

add_executable(online_store_tests
    tests/test_main.cpp
    src/User.cpp
    src/Product.cpp
    src/OrderItem.cpp
    src/Order.cpp
    src/PickupPoint.cpp
    src/Store.cpp
)
target_include_directories(online_store_tests PRIVATE src)
