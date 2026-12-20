#include <cassert>
#include <iostream>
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

void mks::engine::print_cards(std::uint64_t cards) {
    std::uint64_t one {1};

    if((one << 0) & cards) std::cout << "2c ";
    if((one << 1) & cards) std::cout << "3c ";
    if((one << 2) & cards) std::cout << "4c ";
    if((one << 3) & cards) std::cout << "5c ";
    if((one << 4) & cards) std::cout << "6c ";
    if((one << 5) & cards) std::cout << "7c ";
    if((one << 6) & cards) std::cout << "8c ";
    if((one << 7) & cards) std::cout << "9c ";
    if((one << 8) & cards) std::cout << "Tc ";
    if((one << 9) & cards) std::cout << "Jc ";
    if((one << 10) & cards) std::cout << "Qc ";
    if((one << 11) & cards) std::cout << "Kc ";
    if((one << 12) & cards) std::cout << "Ac ";

    if((one << 16) & cards) std::cout << "2d ";
    if((one << 17) & cards) std::cout << "3d ";
    if((one << 18) & cards) std::cout << "4d ";
    if((one << 19) & cards) std::cout << "5d ";
    if((one << 20) & cards) std::cout << "6d ";
    if((one << 21) & cards) std::cout << "7d ";
    if((one << 22) & cards) std::cout << "8d ";
    if((one << 23) & cards) std::cout << "9d ";
    if((one << 24) & cards) std::cout << "Td ";
    if((one << 25) & cards) std::cout << "Jd ";
    if((one << 26) & cards) std::cout << "Qd ";
    if((one << 27) & cards) std::cout << "Kd ";
    if((one << 28) & cards) std::cout << "Ad ";

    if((one << 32) & cards) std::cout << "2h ";
    if((one << 33) & cards) std::cout << "3h ";
    if((one << 34) & cards) std::cout << "4h ";
    if((one << 35) & cards) std::cout << "5h ";
    if((one << 36) & cards) std::cout << "6h ";
    if((one << 37) & cards) std::cout << "7h ";
    if((one << 38) & cards) std::cout << "8h ";
    if((one << 39) & cards) std::cout << "9h ";
    if((one << 40) & cards) std::cout << "Th ";
    if((one << 41) & cards) std::cout << "Jh ";
    if((one << 42) & cards) std::cout << "Qh ";
    if((one << 43) & cards) std::cout << "Kh ";
    if((one << 44) & cards) std::cout << "Ah ";

    if((one << 48) & cards) std::cout << "2s ";
    if((one << 49) & cards) std::cout << "3s ";
    if((one << 50) & cards) std::cout << "4s ";
    if((one << 51) & cards) std::cout << "5s ";
    if((one << 52) & cards) std::cout << "6s ";
    if((one << 53) & cards) std::cout << "7s ";
    if((one << 54) & cards) std::cout << "8s ";
    if((one << 55) & cards) std::cout << "9s ";
    if((one << 56) & cards) std::cout << "Ts ";
    if((one << 57) & cards) std::cout << "Js ";
    if((one << 58) & cards) std::cout << "Qs ";
    if((one << 59) & cards) std::cout << "Ks ";
    if((one << 60) & cards) std::cout << "As ";
}
