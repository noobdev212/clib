project(clib-test)

add_executable(clib-test test.c)
target_include_directories(clib-test PRIVATE .)
target_link_libraries(clib-test PRIVATE clib-static)
