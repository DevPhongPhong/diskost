cmake_minimum_required(VERSION 3.16)

project(diskost
  VERSION 0.1.0
  DESCRIPTION "Diskost base C project"
  LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

set(DISKOST_SOURCES
  src/diskost.c
)

set(DISKOST_PUBLIC_HEADERS
  include/diskost/diskost.h
)

configure_file(
  include/diskost/version.h.in
  "${CMAKE_CURRENT_BINARY_DIR}/include/diskost/version.h"
  @ONLY
)

function(diskost_set_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endfunction()

add_library(diskost_core STATIC ${DISKOST_SOURCES} ${DISKOST_PUBLIC_HEADERS})
add_library(diskost::core ALIAS diskost_core)

target_include_directories(diskost_core
  PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>"
    "$<INSTALL_INTERFACE:include>"
)

target_compile_definitions(diskost_core
  PUBLIC
    DISKOST_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    DISKOST_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    DISKOST_VERSION_PATCH=${PROJECT_VERSION_PATCH}
)

set_target_properties(diskost_core PROPERTIES
  OUTPUT_NAME diskost
  PUBLIC_HEADER "${DISKOST_PUBLIC_HEADERS}"
)

diskost_set_warnings(diskost_core)

add_executable(diskost src/main.c)
target_link_libraries(diskost PRIVATE diskost::core)
diskost_set_warnings(diskost)

enable_testing()

add_executable(diskost_tests tests/test_diskost.c)
target_link_libraries(diskost_tests PRIVATE diskost::core)
diskost_set_warnings(diskost_tests)
add_test(NAME diskost_tests COMMAND diskost_tests)

install(TARGETS diskost diskost_core
  EXPORT diskostTargets
  RUNTIME DESTINATION bin
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  PUBLIC_HEADER DESTINATION include/diskost
)

install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/include/diskost/version.h"
  DESTINATION include/diskost
)
