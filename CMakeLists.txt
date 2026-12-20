cmake_minimum_required(VERSION 3.25)
project(vehicle_telemetry_simulator VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(VTS_SANITIZE "Build with AddressSanitizer and UBSan (GCC/Clang)" OFF)
option(VTS_CLANG_TIDY "Run clang-tidy on project sources" OFF)
option(VTS_COVERAGE "Build with gcov/lcov coverage instrumentation (GCC/Clang)" OFF)

# Third-party code is fetched first so that our strict flags never apply to it.
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG 063de7e9578f82b369302001269680b4b1553359 # v1.18.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

include(CTest)
if(BUILD_TESTING)
  FetchContent_MakeAvailable(googletest)
endif()

if(VTS_SANITIZE AND NOT MSVC)
  add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

if(VTS_COVERAGE AND NOT MSVC)
  add_compile_options(--coverage -O0)
  add_link_options(--coverage)
endif()

add_library(vts_warnings INTERFACE)
if(MSVC)
  target_compile_options(vts_warnings INTERFACE /W4 /WX /permissive-)
else()
  target_compile_options(vts_warnings INTERFACE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Werror)
endif()

if(VTS_CLANG_TIDY)
  find_program(CLANG_TIDY_EXE NAMES clang-tidy REQUIRED)
  set(CMAKE_CXX_CLANG_TIDY ${CLANG_TIDY_EXE})
endif()

add_library(vts_domain
  src/domain/GeoPosition.cpp
  src/domain/Heading.cpp
  src/domain/Speed.cpp
)
target_include_directories(vts_domain PUBLIC include)
target_link_libraries(vts_domain PRIVATE vts_warnings)

if(BUILD_TESTING)
  add_executable(vts_unit_tests
    tests/unit/GeoPositionTest.cpp
    tests/unit/HeadingTest.cpp
    tests/unit/SpeedTest.cpp
  )
  target_link_libraries(vts_unit_tests PRIVATE vts_domain vts_warnings GTest::gtest_main)
  include(GoogleTest)
  gtest_discover_tests(vts_unit_tests)
endif()
