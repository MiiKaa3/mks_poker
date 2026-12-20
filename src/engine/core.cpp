#include <cassert>
#include <bit>
#include "engine/core.hpp"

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

    std::uint64_t one {1};

    if((one << 0) & cards) out << "2c ";
    if((one << 1) & cards) out << "3c ";
    if((one << 2) & cards) out << "4c ";
    if((one << 3) & cards) out << "5c ";
    if((one << 4) & cards) out << "6c ";
    if((one << 5) & cards) out << "7c ";
    if((one << 6) & cards) out << "8c ";
    if((one << 7) & cards) out << "9c ";
    if((one << 8) & cards) out << "Tc ";
    if((one << 9) & cards) out << "Jc ";
    if((one << 10) & cards) out << "Qc ";
    if((one << 11) & cards) out << "Kc ";
    if((one << 12) & cards) out << "Ac ";

    if((one << 16) & cards) out << "2d ";
    if((one << 17) & cards) out << "3d ";
    if((one << 18) & cards) out << "4d ";
    if((one << 19) & cards) out << "5d ";
    if((one << 20) & cards) out << "6d ";
    if((one << 21) & cards) out << "7d ";
    if((one << 22) & cards) out << "8d ";
    if((one << 23) & cards) out << "9d ";
    if((one << 24) & cards) out << "Td ";
    if((one << 25) & cards) out << "Jd ";
    if((one << 26) & cards) out << "Qd ";
    if((one << 27) & cards) out << "Kd ";
    if((one << 28) & cards) out << "Ad ";

    if((one << 32) & cards) out << "2h ";
    if((one << 33) & cards) out << "3h ";
    if((one << 34) & cards) out << "4h ";
    if((one << 35) & cards) out << "5h ";
    if((one << 36) & cards) out << "6h ";
    if((one << 37) & cards) out << "7h ";
    if((one << 38) & cards) out << "8h ";
    if((one << 39) & cards) out << "9h ";
    if((one << 40) & cards) out << "Th ";
    if((one << 41) & cards) out << "Jh ";
    if((one << 42) & cards) out << "Qh ";
    if((one << 43) & cards) out << "Kh ";
    if((one << 44) & cards) out << "Ah ";

    if((one << 48) & cards) out << "2s ";
    if((one << 49) & cards) out << "3s ";
    if((one << 50) & cards) out << "4s ";
    if((one << 51) & cards) out << "5s ";
    if((one << 52) & cards) out << "6s ";
    if((one << 53) & cards) out << "7s ";
    if((one << 54) & cards) out << "8s ";
    if((one << 55) & cards) out << "9s ";
    if((one << 56) & cards) out << "Ts ";
    if((one << 57) & cards) out << "Js ";
    if((one << 58) & cards) out << "Qs ";
    if((one << 59) & cards) out << "Ks ";
    if((one << 60) & cards) out << "As ";
}
