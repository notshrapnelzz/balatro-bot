cmake_minimum_required(VERSION 3.15)

if (MSVC)
    add_compile_options(/FS)
endif()

project(MyApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(CURL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(magic_enum CONFIG REQUIRED)

# Executable
add_executable(main main.cpp)

target_include_directories(main PRIVATE 
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

# Link libraries
target_link_libraries(main PRIVATE
    CURL::libcurl
    nlohmann_json::nlohmann_json
    magic_enum::magic_enum
)