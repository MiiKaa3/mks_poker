#include <iostream>
#include <cstdint>
#include "engine/core.hpp"
#include "engine/random.hpp"

int main() {
    
#ifdef __EMSCRIPTEN__
    std::cout << "Hello WebAssembly!" << std::endl;
#elif defined(_WIN32)
  #ifdef NDEBUG
    std::cout << "Hello Windows (Release)!" << std::endl;
  #else
    std::cout << "Hello Windows (Debug)!" << std::endl;
  #endif
#else
  #ifdef NDEBUG
    std::cout << "Hello Native (Release)!" << std::endl;
  #else
    std::cout << "Hello Native (Debug)!" << std::endl;
  #endif
#endif

    std::uint64_t deck = mks::engine::construct_deck();
    std::uint64_t hand { 0 };

    mks::engine::print_cards(deck);
    std::cout << "| ";
    mks::engine::print_cards(hand);
    std::cout << std::endl;

    mks::engine::draw(deck, hand, 16);

    mks::engine::print_cards(deck);
    std::cout << "| ";
    mks::engine::print_cards(hand);
    std::cout << std::endl;

    mks::engine::draw(deck, hand, 16);

    mks::engine::print_cards(deck);
    std::cout << "| ";
    mks::engine::print_cards(hand);
    std::cout << std::endl;

    return 0;
}
