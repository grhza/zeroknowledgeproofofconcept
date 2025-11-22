
cmake_minimum_required(VERSION 3.10)

project(ZKPSDK CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SDK_SOURCES
        src/zkp_auth_client.cpp
        src/zkp_verifier.cpp
)

include_directories("include")

add_executable(${PROJECT_NAME}_test main.cpp ${SDK_SOURCES})

set_target_properties(${PROJECT_NAME}_test PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin"
)
