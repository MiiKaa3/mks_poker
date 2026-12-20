#ifndef MKS_POKER_CORE_HPP
#define MKS_POKER_CORE_HPP

#include <array>
#include <cstdint>
#include <iostream>

namespace mks::engine {

[[nodiscard]] constexpr std::uint64_t construct_deck() {
    return std::uint64_t { 0b0001111111111111'0001111111111111'0001111111111111'0001111111111111 };
}

std::uint64_t draw(std::uint64_t& src, std::uint64_t& dst, std::uint32_t i);
void print_cards(std::uint64_t cards, std::ostream& out = std::cout);

template <std::size_t N>
struct Table {
    std::uint64_t deck { construct_deck() };
    std::uint64_t board { 0 };
    std::uint64_t burn { 0 };
    std::array<std::uint64_t, N> player {};
};

}

#endif  // MKS_POKER_CORE_HPP
