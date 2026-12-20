#include "engine/random.hpp"

static std::mt19937 init_random_generator(std::uint64_t seed) {
    std::uint32_t low = static_cast<std::uint32_t>(seed);
    std::uint32_t high = static_cast<std::uint32_t>(seed >> 32);
    std::seed_seq seq { low, high };
    return std::mt19937(seq);
}

mks::engine::Random::Random(std::uint64_t seed) :
    initial_seed (seed),
    gen (init_random_generator(seed)) {

}

std::uint32_t mks::engine::Random::next_u32() {
    return static_cast<std::uint32_t>(gen());
}

std::uint32_t mks::engine::Random::uniform(std::uint32_t n) {
    assert(n != 0);

    const std::uint32_t threshold = (std::uint32_t{0} - n) % n;

    while (true) {
        std::uint32_t x = next_u32();
        if (x >= threshold) {
            return x % n;
        }
    }
}

