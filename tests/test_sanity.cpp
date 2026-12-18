#include <catch2/catch_test_macros.hpp>

// The simplest possible test: proves Catch2 builds, links and runs.
TEST_CASE("Catch2 is wired up", "[sanity]") {
    REQUIRE(1 + 1 == 2);
}
