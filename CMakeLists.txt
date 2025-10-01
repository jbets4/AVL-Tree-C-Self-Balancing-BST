cmake_minimum_required(VERSION 3.16)
project(P1_Catch_Template CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
        catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.6.0
)
FetchContent_MakeAvailable(catch2)

# Tests target (Catch2 provides main)
add_executable(Tests
        test/test.cpp
        src/AVL.cpp
)
target_include_directories(Tests PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src
)
target_link_libraries(Tests PRIVATE Catch2::Catch2WithMain)

# Optional: standalone app if you want it
add_executable(Main
        src/main.cpp
        src/AVL.cpp
)
target_include_directories(Main PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/src
)

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang|GNU")
        target_compile_options(Tests PRIVATE -Wall -Wextra -Wpedantic)
        target_compile_options(Main  PRIVATE -Wall -Wextra -Wpedantic)
endif()
