cmake_minimum_required(VERSION 3.16)

if((CMAKE_HOST_SYSTEM_NAME STREQUAL "Darwin" OR CMAKE_SYSTEM_NAME STREQUAL "Darwin")
   AND NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET
   AND "$ENV{MACOSX_DEPLOYMENT_TARGET}" STREQUAL "")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Minimum macOS version")
endif()

project(svid VERSION 0.1.0 LANGUAGES CXX)

find_package(PkgConfig REQUIRED)
pkg_check_modules(MPV REQUIRED IMPORTED_TARGET mpv)

add_executable(svid src/main.cpp)
target_compile_features(svid PRIVATE cxx_std_11)
target_link_libraries(svid PRIVATE PkgConfig::MPV)

if(APPLE)
    enable_language(OBJCXX)
    target_sources(svid PRIVATE src/macos.mm)
    set_target_properties(svid PROPERTIES OBJCXX_STANDARD 11 OBJCXX_STANDARD_REQUIRED YES)
    find_library(COCOA_FRAMEWORK Cocoa)
    if(NOT COCOA_FRAMEWORK)
        message(FATAL_ERROR "Cocoa framework not found")
    endif()
    target_link_libraries(svid PRIVATE ${COCOA_FRAMEWORK})
endif()

install(TARGETS svid RUNTIME DESTINATION bin)
