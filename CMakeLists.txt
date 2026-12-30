cmake_minimum_required(VERSION 3.14...4.4)

project(CLIB LANGUAGES C VERSION "1.0")

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  set(CLIB_MAINPROJ ON)
else()
  set(CLIB_MAINPROJ OFF)
endif()

include(CMakeDependentOption)
option(CLIB_TEST_LIBRARY "Build the CLIB test library" ON)
cmake_dependent_option(CLIB_TEST "Build the test directory" "${CLIB_MAINPROJ}" CLIB_TEST_LIBRARY OFF)

add_library(clib-static STATIC)
target_sources(clib-static 
  PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/src/prand.c"
)
target_include_directories(clib-static
  PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

include(CheckCCompilerFlag)
function(add_compiler_flag TARGET FLAG)
  check_c_compiler_flag("${FLAG}" HAS_OPTION)
  if(HAS_OPTION)
    target_compile_options(${TARGET} PRIVATE ${FLAG})
  endif()
endfunction()

if(CLIB_TEST)
  add_subdirectory(test)
endif()
