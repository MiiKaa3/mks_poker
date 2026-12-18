#include "engine/random.hpp"
#include <random>

void mks::engine::init(std::uint32_t seed) {
    std::mt19937 gen(seed);
}

