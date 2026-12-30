cmake_minimum_required(VERSION 3.16)
project(trayscan LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_library(trayscan_core
  src/image.cpp
  src/components.cpp
  src/measure.cpp
  src/grade.cpp)
target_include_directories(trayscan_core PUBLIC include)
if(MSVC)
  target_compile_options(trayscan_core PRIVATE /W4)
else()
  target_compile_options(trayscan_core PRIVATE -Wall -Wextra)
endif()

add_executable(trayscan src/cli.cpp)
target_link_libraries(trayscan PRIVATE trayscan_core)

enable_testing()
foreach(name image components measure grade trays mine)
  add_executable(test_${name} tests/test_${name}.cpp)
  target_link_libraries(test_${name} PRIVATE trayscan_core)
  target_include_directories(test_${name} PRIVATE tests)
  target_compile_definitions(test_${name} PRIVATE TRAYSCAN_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
  add_test(NAME ${name} COMMAND test_${name})
endforeach()
