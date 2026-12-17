cmake_minimum_required(VERSION 3.20)
project(mks_poker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(mks_poker src/main.cpp)

if(EMSCRIPTEN)
  # Emit poker.html (+ poker.js, poker.wasm) with Emscripten's default page
  set_target_properties(mks_poker PROPERTIES SUFFIX ".html")
endif()
