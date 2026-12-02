cmake_minimum_required(VERSION 3.16)

# If VCPKG_ROOT is set, use that vcpkg installation automatically.
# Alternatively, pass -DCMAKE_TOOLCHAIN_FILE=<path-to-vcpkg-toolchain>
# when configuring the project.
if(DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(
        CMAKE_TOOLCHAIN_FILE
        "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
        CACHE STRING " vcpkg toolchain file"
    )
endif()

project(RestaurantCloudSystem LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_library(SQLiteStatic STATIC include/sqlite-amalgamation-3510300/sqlite3.c)
set_target_properties(SQLiteStatic PROPERTIES LINKER_LANGUAGE C)

add_executable(RestaurantApp main.cpp)
target_include_directories(RestaurantApp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
find_package(libpqxx CONFIG REQUIRED)

target_link_libraries(RestaurantApp PRIVATE
    libpqxx::pqxx
    SQLiteStatic
)

if(BUILD_TESTING)
    add_executable(RestaurantTests tests.cpp)
    target_include_directories(RestaurantTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

    target_link_libraries(RestaurantTests PRIVATE
        libpqxx::pqxx
        SQLiteStatic
    )

    add_test(NAME RestaurantTests COMMAND RestaurantTests)
endif()
