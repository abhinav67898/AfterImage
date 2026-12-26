cmake_minimum_required(VERSION 3.25)

project(
    AfterImage
    VERSION 0.5.0
    DESCRIPTION "It's a top-down survival Game where your past moments will become your own nemesis"
    LANGUAGES C CXX
)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(BUILD_EXAMPLES OFF)
set(BUILD_SHARED_LIBS OFF)

include(FetchContent) 
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git 
    GIT_TAG 6.2
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

add_executable(AfterImage WIN32 src/main.cpp src/Animation.cpp src/Player.cpp src/Recorder.cpp src/Ghost.cpp src/World.cpp src/Camera.cpp src/Orb.cpp src/Game.cpp src/UI.cpp src/Menu.cpp)
target_link_libraries(AfterImage PRIVATE raylib)
target_include_directories(AfterImage PRIVATE include/)
if(EMSCRIPTEN) 
    set_target_properties(AfterImage PROPERTIES SUFFIX ".html" OUTPUT_NAME "index")
    target_link_options(AfterImage PRIVATE --preload-file ${CMAKE_SOURCE_DIR}/assets@/assets)
endif()