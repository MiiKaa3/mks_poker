#ifndef MKS_POKER_CARDS_HPP
#define MKS_POKER_CARDS_HPP

#include <cstdint>
#include <iostream>

namespace mks::engine {

[[nodiscard]] constexpr std::uint64_t construct_deck() {
    return std::uint64_t { 0b0001111111111111'0001111111111111'0001111111111111'0001111111111111 };
}

std::uint64_t draw(std::uint64_t& src, std::uint64_t& dst, std::uint32_t i);
void print_cards(std::uint64_t cards, std::ostream& out = std::cout);

}

#endif  // MKS_POKER_CARDS_HPP
