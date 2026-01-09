cmake_minimum_required(VERSION 3.16)
project(SecureMessagingProtocol LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Create executable
add_executable(SecureMessagingProtocol ${SOURCES})

# Tell CMake where to find headers
target_include_directories(SecureMessagingProtocol PRIVATE
        /opt/homebrew/include
)

# Tell CMake where to find libs (optional but safer)
target_link_directories(SecureMessagingProtocol PRIVATE
        /opt/homebrew/lib
)

# Link libsodium
target_link_libraries(SecureMessagingProtocol PRIVATE sodium)
