cmake_minimum_required(VERSION 3.16)
project(SecureMessagingProtocol)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories for headers
include_directories(src)

# Source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Define the executable
add_executable(SecureMessagingProtocol ${SOURCES})
