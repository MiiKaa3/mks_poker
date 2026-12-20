#ifndef MKS_POKER_TABLE_HPP
#define MKS_POKER_TABLE_HPP

#include <array>
#include <cstdint>
#include "engine/cards.hpp"

namespace mks::engine {

template <std::size_t N>
struct Table {
    std::uint64_t deck { construct_deck() };
    std::uint64_t board { 0 };
    std::uint64_t burn { 0 };
    std::array<std::uint64_t, N> player {};
};

}

#endif  // MKS_POKER_TABLE_HPP
