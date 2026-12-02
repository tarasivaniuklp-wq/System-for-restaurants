cmake_minimum_required(VERSION 3.15)

set(CMAKE_TOOLCHAIN_FILE "D:/Programing/C++/OOP/vcpkg/scripts/buildsystems/vcpkg.cmake")

project(RestaurantCloudSystem)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

find_package(libpqxx CONFIG REQUIRED)

add_library(SQLiteStatic STATIC include/sqlite-amalgamation-3510300/sqlite3.c)
set_target_properties(SQLiteStatic PROPERTIES LINKER_LANGUAGE C)

add_executable(RestaurantApp main.cpp)

target_link_libraries(RestaurantApp PRIVATE 
    libpqxx::pqxx 
    SQLiteStatic
)

add_executable(RestaurantTests testing.cpp)
target_link_libraries(RestaurantTests PRIVATE 
    libpqxx::pqxx 
    SQLiteStatic
)
