cmake_minimum_required(VERSION 3.16)
project(SecureMessagingProtocol LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find all cpp files recursively
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Create executable
add_executable(SecureMessagingProtocol ${SOURCES})

# Include directories for project headers + system libs
target_include_directories(SecureMessagingProtocol PRIVATE
        ${PROJECT_SOURCE_DIR}/src
        /opt/homebrew/include
)

# Optional: link directories for libs (if needed)
target_link_directories(SecureMessagingProtocol PRIVATE
        /opt/homebrew/lib
)

# Link libsodium
target_link_libraries(SecureMessagingProtocol PRIVATE sodium)