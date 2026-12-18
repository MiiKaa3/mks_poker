#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <numeric>
#include <random>
#include <vector>

#include "engine/random.hpp"

// Not `using mks::engine::random;`: at global scope that collides with POSIX
// random() from <stdlib.h>. A namespace alias sidesteps it.
namespace eng = mks::engine;

// ---------------------------------------------------------------------------
// Standard library check
// ---------------------------------------------------------------------------

TEST_CASE("std::mt19937 matches the value the C++ standard specifies", "[random][std]") {
    // [rand.predef]: the 10000th output of a default-constructed std::mt19937
    // must be 4123659995. If this fails, the platform's standard library is broken.
    std::mt19937 gen;
    gen.discard(9999);
    REQUIRE(gen() == 4123659995u);
}

// ---------------------------------------------------------------------------
// Golden values
//
// These were generated once from the implementation and frozen. They must be
// identical on every platform (native, Windows, WASM). If one fails, either
// the RNG changed (intentional? then regenerate) or a platform difference
// crept in (a real bug).
// ---------------------------------------------------------------------------

TEST_CASE("next_u32: golden sequence for seed 67", "[random][golden]") {
    eng::random rng{67};
    const std::array<std::uint32_t, 10> expected{
        916852722u,  2392709928u, 4180667097u, 3709394777u, 4264305286u,
        1881782058u, 1858207333u, 3865252592u, 2114031021u, 1174615545u,
    };
    for (auto e : expected) {
        REQUIRE(rng.next_u32() == e);
    }
}

TEST_CASE("next_u32: the upper 32 bits of the seed matter", "[random][golden]") {
    // Same low 32 bits as seed 67, different high bits. Before the seed_seq
    // fix, these two seeds would have produced identical streams.
    eng::random rng{67ull | (1ull << 32)};
    const std::array<std::uint32_t, 5> expected{
        368269310u, 3252604841u, 2992212076u, 2344170856u, 4272470690u,
    };
    for (auto e : expected) {
        REQUIRE(rng.next_u32() == e);
    }
}

TEST_CASE("uniform: golden sequence for seed 67, n = 52", "[random][golden]") {
    eng::random rng{67};
    const std::array<std::uint32_t, 10> expected{6, 24, 9, 49, 46, 26, 21, 32, 37, 25};
    for (auto e : expected) {
        REQUIRE(rng.uniform(52) == e);
    }
}

TEST_CASE("shuffle: golden deck for seed 67", "[random][golden]") {
    eng::random rng{67};
    std::array<int, 52> deck{};
    std::iota(deck.begin(), deck.end(), 0);
    rng.shuffle(deck);

    const std::array<int, 52> expected{
        44, 40, 31, 28, 36, 16, 14, 9,  35, 37, 13, 23, 49, 15, 32, 5,  1,  42,
        19, 7,  41, 3,  24, 0,  50, 39, 21, 17, 29, 46, 8,  18, 38, 30, 12, 4,
        33, 45, 10, 26, 20, 34, 43, 25, 2,  27, 51, 22, 11, 47, 48, 6,
    };
    REQUIRE(deck == expected);
}

// ---------------------------------------------------------------------------
// Properties
// ---------------------------------------------------------------------------

TEST_CASE("Same seed gives the same stream", "[random]") {
    eng::random a{123456789};
    eng::random b{123456789};
    for (int i = 0; i < 1000; ++i) {
        REQUIRE(a.next_u32() == b.next_u32());
    }
}

TEST_CASE("seed() returns the seed the generator was built with", "[random]") {
    eng::random rng{0xDEADBEEFCAFEBABEull};
    rng.next_u32();
    REQUIRE(rng.seed() == 0xDEADBEEFCAFEBABEull);
}

TEST_CASE("uniform stays in range", "[random]") {
    eng::random rng{1};

    SECTION("n = 1 always gives 0") {
        for (int i = 0; i < 1000; ++i) {
            REQUIRE(rng.uniform(1) == 0u);
        }
    }

    SECTION("results are always < n") {
        for (std::uint32_t n : {2u, 3u, 52u, 1000u, 4294967295u}) {
            for (int i = 0; i < 1000; ++i) {
                REQUIRE(rng.uniform(n) < n);
            }
        }
    }
}

TEST_CASE("uniform(52) is unbiased (chi-square)", "[random][statistics]") {
    // Draw 52 * 20,000 values and compare bucket counts to the expected 20,000.
    // The chi-square statistic has 51 degrees of freedom; 51 is its mean and
    // 86.7 is the 0.1% critical value. The seed is fixed, so this test is
    // deterministic: it can't be flaky, it either passes or it doesn't.
    constexpr std::uint32_t n = 52;
    constexpr int per_bucket = 20'000;

    eng::random rng{2024};
    std::array<int, n> counts{};
    for (int i = 0; i < static_cast<int>(n) * per_bucket; ++i) {
        ++counts[rng.uniform(n)];
    }

    double chi2 = 0.0;
    for (int c : counts) {
        const double d = c - per_bucket;
        chi2 += d * d / per_bucket;
    }
    REQUIRE(chi2 < 86.7);
}

TEST_CASE("shuffle produces a permutation", "[random]") {
    eng::random rng{7};

    SECTION("empty and single-element inputs are fine") {
        std::vector<int> empty;
        rng.shuffle(empty);
        REQUIRE(empty.empty());

        std::array<int, 1> one{42};
        rng.shuffle(one);
        REQUIRE(one[0] == 42);
    }

    SECTION("a 52-card deck keeps exactly the same cards") {
        std::vector<int> deck(52);
        std::iota(deck.begin(), deck.end(), 0);
        rng.shuffle(deck);

        std::vector<int> sorted = deck;
        std::sort(sorted.begin(), sorted.end());
        std::vector<int> original(52);
        std::iota(original.begin(), original.end(), 0);
        REQUIRE(sorted == original);
    }
}

TEST_CASE("shuffle hits all 6 orderings of 3 elements equally often", "[random][statistics]") {
    // A correct Fisher-Yates gives each of the 3! = 6 orderings with probability
    // 1/6. Sattolo's off-by-one (uniform(i) instead of uniform(i + 1)) would only
    // ever produce 2 of them, so the size check alone catches that bug.
    constexpr int trials = 600'000;
    constexpr int expected = trials / 6;

    eng::random rng{99};
    std::map<std::array<int, 3>, int> counts;
    for (int t = 0; t < trials; ++t) {
        std::array<int, 3> a{0, 1, 2};
        rng.shuffle(a);
        ++counts[a];
    }

    REQUIRE(counts.size() == 6);
    for (const auto& [ordering, count] : counts) {
        // Within 2% of 100,000 (a standard deviation here is about 290).
        REQUIRE(count > expected * 98 / 100);
        REQUIRE(count < expected * 102 / 100);
    }
}
