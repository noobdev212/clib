cmake_minimum_required(VERSION 3.14...4.4)

project(clib LANGUAGES C VERSION "1.0")

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  set(CLIB_MAINPROJ ON)
  message(STATUS "clib is recognized as main project")
else()
  set(CLIB_MAINPROJ OFF)
  message(STATUS "clib is recognized as vendor")
endif()

include(CMakeDependentOption)
option(CLIB_TEST_LIBRARY "Build the CLIB test library" ON)
cmake_dependent_option(CLIB_TEST "Build the test directory" "${CLIB_MAINPROJ}" CLIB_TEST_LIBRARY OFF)
message(STATUS "Test Directory: ${CLIB_TEST_LIBRARY}")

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
    message(STATUS "Flag Option: ${HAS_OPTION}")
    target_compile_options(${TARGET} PRIVATE ${FLAG})
  endif()
endfunction()

include(CheckIncludeFile)
function(check_dependency TARGET INCLUDE)
  check_include_file(${INCLUDE} HAS_DEP)
  if(HAS_DEP)
    string(REGEX REPLACE "\.h$" "" AGG_DEP "${INCLUDE}")
    string(TOUPPER "${AGG_DEP}" AGG_DEP)
    message(STATUS "Dep Includes: ${AGG_DEP}")
    target_compile_definitions(${TARGET} PRIVATE AGG_DEP)
  endif()
endfunction()

check_dependency(clib-static unistd.h)
check_dependency(clib-static pthread.h)

if(CLIB_TEST)
  add_subdirectory(test)
endif()
