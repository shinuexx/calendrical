cmake_minimum_required(VERSION 3.20)
project(calendrical_package_consumer LANGUAGES CXX)

find_package(calendrical 0.3 CONFIG REQUIRED)

get_target_property(public_includes calendrical::calendrical INTERFACE_INCLUDE_DIRECTORIES)
foreach(include_dir IN LISTS public_includes)
    file(TO_CMAKE_PATH "${include_dir}" include_path)
    if(include_path MATCHES "(^|/)internal/inc(/|$)")
        message(FATAL_ERROR "Installed calendrical target exposes a private include path: ${include_dir}")
    endif()
endforeach()

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE calendrical::calendrical)
