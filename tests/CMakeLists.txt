include(FetchContent)

# Emscripten disables C++ exception catching by default. Catch2 uses exceptions
# to stop a test case when a REQUIRE fails, so turn catching on for the tests
# (and for Catch2 itself, which is built from inside this directory).
if(EMSCRIPTEN)
  add_compile_options(-fexceptions)
  add_link_options(-fexceptions -sALLOW_MEMORY_GROWTH=1)
endif()

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.16.1   # pinned: same dependency on every machine, every build
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(Catch2)

add_executable(mks_poker_tests
  test_sanity.cpp
  test_random.cpp
)
target_link_libraries(mks_poker_tests PRIVATE
  mks_poker_engine
  Catch2::Catch2WithMain   # Catch2 provides main()
)
mks_set_warnings(mks_poker_tests)

if(EMSCRIPTEN)
  # Register the whole executable as one test; CTest runs it under Node
  # automatically via the toolchain's CMAKE_CROSSCOMPILING_EMULATOR.
  add_test(NAME mks_poker_tests COMMAND mks_poker_tests)
else()
  # Register every TEST_CASE as its own CTest test.
  list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
  include(Catch)
  catch_discover_tests(mks_poker_tests)
endif()
