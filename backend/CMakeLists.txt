cmake_minimum_required(VERSION 3.20)

project(food_delivery_system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(FDS_ENABLE_MYSQL "Build MySQL repository implementation" OFF)

find_package(CURL REQUIRED)

file(GLOB_RECURSE FOOD_DELIVERY_SOURCES CONFIGURE_DEPENDS
        src/*.cpp
)

if (NOT FDS_ENABLE_MYSQL)
    list(FILTER FOOD_DELIVERY_SOURCES EXCLUDE REGEX ".*/mysql/.*")
endif()

add_executable(food_delivery_system
        ${FOOD_DELIVERY_SOURCES}
)

target_include_directories(food_delivery_system PRIVATE
        include
)

target_link_libraries(food_delivery_system PRIVATE CURL::libcurl)

target_compile_features(food_delivery_system PRIVATE cxx_std_20)

target_compile_definitions(food_delivery_system PRIVATE
        FOOD_DELIVERY_PROJECT_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

if (FDS_ENABLE_MYSQL)
    find_path(MYSQL_INCLUDE_DIR mysql.h
            PATH_SUFFIXES mysql
            PATHS
            /opt/homebrew/opt/mysql-client/include
            /opt/homebrew/include
            /usr/local/opt/mysql-client/include
            /usr/local/include
            /usr/include)
    find_library(MYSQL_CLIENT_LIBRARY mysqlclient
            PATHS
            /opt/homebrew/opt/mysql-client/lib
            /opt/homebrew/lib
            /usr/local/opt/mysql-client/lib
            /usr/local/lib
            /usr/lib)
    if (NOT MYSQL_INCLUDE_DIR OR NOT MYSQL_CLIENT_LIBRARY)
        message(FATAL_ERROR "MySQL client library not found. Install mysql-client or MySQL Connector/C, then configure with -DFDS_ENABLE_MYSQL=ON.")
    endif()
    target_include_directories(food_delivery_system PRIVATE ${MYSQL_INCLUDE_DIR})
    target_link_libraries(food_delivery_system PRIVATE ${MYSQL_CLIENT_LIBRARY})
    target_compile_definitions(food_delivery_system PRIVATE FDS_ENABLE_MYSQL=1)
endif()
