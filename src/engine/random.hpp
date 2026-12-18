#ifndef MKS_POKER_RANDOM_HPP
#define MKS_POKER_RANDOM_HPP

#include <cstdint>
#include <random>

namespace mks::engine {

class random {
public:
    explicit random(std::uint64_t);
    std::uint32_t next_u32();
    std::uint32_t uniform(std::uint32_t n);
private:
    uint64_t initial_seed;
    std::mt19937 gen;
};

}

#endif  // MKS_POKER_RANDOM_HPP
