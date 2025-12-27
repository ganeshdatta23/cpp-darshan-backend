cmake_minimum_required(VERSION 3.16)
project(darshan_backend)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use third_party libraries
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../third_party/nlohmann)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../third_party/crow/include)

# Find system libraries
find_package(Threads REQUIRED)

# Add executable with minimal source files
add_executable(darshan_backend
    ../src/main_simple.cpp
)

# Include directories
target_include_directories(darshan_backend PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

# Link libraries
target_link_libraries(darshan_backend PRIVATE
    Threads::Threads
)

# Compiler flags
if(MSVC)
    target_compile_options(darshan_backend PRIVATE /W4)
else()
    target_compile_options(darshan_backend PRIVATE -Wall -Wextra -pthread)
endif()

# Windows specific libraries
if(WIN32)
    target_link_libraries(darshan_backend PRIVATE ws2_32 wsock32)
endif()