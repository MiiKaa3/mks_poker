#include <iostream>
#include <cstdint>
#include "engine/cards.hpp"
#include "engine/table.hpp"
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

    mks::engine::Table<8> table;

    mks::engine::print_cards(table.deck);
    std::cout << "| ";
    mks::engine::print_cards(table.player[0]);
    std::cout << std::endl;

    mks::engine::draw(table.deck, table.player[0], 12);

    mks::engine::print_cards(table.deck);
    std::cout << "| ";
    mks::engine::print_cards(table.player[0]);
    std::cout << std::endl;

    mks::engine::draw(table.deck, table.player[0], 29);

    mks::engine::print_cards(table.deck);
    std::cout << "| ";
    mks::engine::print_cards(table.player[0]);
    std::cout << std::endl;

    return 0;
}
