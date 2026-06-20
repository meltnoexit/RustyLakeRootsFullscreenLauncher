cmake_minimum_required(VERSION 3.15)
project(RustyLakeRootsFullscreenLauncher)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

add_executable(RustyLakeRootsFullscreenLauncher WIN32
    main.cpp
    KeyboardLLHook.cpp
    TargetWindow.cpp
    util.cpp
)
