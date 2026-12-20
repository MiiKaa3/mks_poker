cmake_minimum_required(VERSION 3.25)
project(mks_poker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MKS_BUILD_TESTS "Build the mks_poker test suite" ON)

# Strict warnings, spelled correctly for each compiler.
function(mks_set_warnings target)
  target_compile_options(${target} PRIVATE
    $<IF:$<CXX_COMPILER_ID:MSVC>,/W4,-Wall -Wextra -Wpedantic>)
endfunction()

# --- Engine library ---------------------------------------------------------
add_library(mks_poker_engine STATIC
  src/engine/cards.cpp
  src/engine/table.cpp
  src/engine/random.cpp
)
target_include_directories(mks_poker_engine PUBLIC src)
mks_set_warnings(mks_poker_engine)

# --- App --------------------------------------------------------------------
add_executable(mks_poker src/main.cpp)
target_link_libraries(mks_poker PRIVATE mks_poker_engine)
mks_set_warnings(mks_poker)

if(EMSCRIPTEN)
  # Emit mks_poker.html (+ mks_poker.js, mks_poker.wasm) with Emscripten's default page
  set_target_properties(mks_poker PROPERTIES SUFFIX ".html")
endif()

# --- Tests ------------------------------------------------------------------
if(MKS_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
