cmake_minimum_required(VERSION 3.16)
project(darshan_backend)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(unofficial-httplib CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(unofficial-libpq CONFIG REQUIRED)
find_package(jwt-cpp CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)

# Add executable
add_executable(darshan_backend
    src/main.cpp
    src/db/database.cpp
    src/auth/auth_service.cpp
    src/spiritual/spiritual_service.cpp
    src/locations/location_service.cpp
    src/events/event_service.cpp
    src/compass/compass_service.cpp
    src/utils/env.cpp
    src/utils/bcrypt.cpp
    src/utils/jwt.cpp
    src/models/user.cpp
    src/models/event.cpp
    src/models/location.cpp
    src/models/spiritual_activity.cpp
)

# Include directories
target_include_directories(darshan_backend PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link libraries
target_link_libraries(darshan_backend PRIVATE
    unofficial::httplib::httplib
    nlohmann_json::nlohmann_json
    unofficial::libpq::libpq
    jwt-cpp::jwt-cpp
    OpenSSL::SSL
    OpenSSL::Crypto
)

# Compiler flags
if(MSVC)
    target_compile_options(darshan_backend PRIVATE /W4)
else()
    target_compile_options(darshan_backend PRIVATE -Wall -Wextra -pthread)
    target_link_libraries(darshan_backend PRIVATE pthread)
endif()