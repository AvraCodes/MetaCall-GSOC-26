cmake_minimum_required(VERSION 3.10)

# Add executable
add_executable(reflect_manual_test reflect_test.c)

# Link against MetaCall libraries
target_link_libraries(reflect_manual_test
    metacalld
    reflectd
)

# Include directories
target_include_directories(reflect_manual_test PRIVATE
    ${CMAKE_SOURCE_DIR}/source/reflect/include
    ${CMAKE_SOURCE_DIR}/source/metacall/include
)
