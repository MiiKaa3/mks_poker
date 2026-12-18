cmake_minimum_required(VERSION 3.25)
project(mks_poker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(mks_poker_engine STATIC src/engine/core.cpp src/engine/random.cpp)
target_include_directories(mks_poker_engine PUBLIC src)

add_executable(mks_poker src/main.cpp)
target_link_libraries(mks_poker PRIVATE mks_poker_engine)


if(EMSCRIPTEN)
  # Emit poker.html (+ poker.js, poker.wasm) with Emscripten's default page
  set_target_properties(mks_poker PROPERTIES SUFFIX ".html")
endif()
