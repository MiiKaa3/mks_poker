#include "engine/random.hpp"

static std::mt19937 init_random_generator(std::uint64_t seed) {
    std::uint32_t low = static_cast<std::uint32_t>(seed);
    std::uint32_t high = static_cast<std::uint32_t>(seed >> 32);
    std::seed_seq seq { low, high };
    return std::mt19937(seq);
}

mks::engine::random::random(std::uint64_t seed) :
    initial_seed (seed),
    gen (init_random_generator(seed)) {

}

std::uint32_t mks::engine::random::next_u32() {
    return static_cast<std::uint32_t>(gen());
}

std::uint32_t mks::engine::random::uniform(std::uint32_t n) {
    return 0;
}

