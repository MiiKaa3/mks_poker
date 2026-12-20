#include <bit>
#include <cassert>
#include <string_view>
#include "engine/cards.hpp"

std::uint64_t mks::engine::draw(std::uint64_t& src, std::uint64_t& dst, std::uint32_t i) {
    assert(i < static_cast<std::uint32_t>(std::popcount(src)));

    std::uint64_t tmp = src;
    for (std::uint32_t a = 0; a < i; ++a) {
        tmp &= (tmp - 1);
    }

    std::uint64_t card = std::uint64_t{1} << std::countr_zero(tmp);
    src &= ~card;
    dst |= card;

    return card;
}

void mks::engine::print_cards(std::uint64_t cards, std::ostream& out) {
    assert((cards & ~construct_deck()) == 0);    // ensure no gap bits set
    cards &= construct_deck();                   // ignore gap bits

    constexpr std::string_view rank = "23456789TJQKA";
    constexpr std::string_view suit = "cdhs";

    while (cards != 0) {
        const int bit = std::countr_zero(cards);
        out << rank[bit % 16] << suit[bit / 16] << ' ';
        cards &= cards - 1;
    }
}
