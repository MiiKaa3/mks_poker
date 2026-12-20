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

    mks::engine::Random rng { 67 };
    mks::engine::Table<2> table;
    mks::engine::print_table(table);

    mks::engine::draw_player(table, 0, rng);
    mks::engine::draw_player(table, 1, rng);
    mks::engine::print_table(table);

    mks::engine::draw_player(table, 0, rng);
    mks::engine::draw_player(table, 1, rng);
    mks::engine::print_table(table);

    mks::engine::draw_burn(table, rng);
    mks::engine::draw_flop(table, rng);
    mks::engine::print_table(table);

    mks::engine::draw_burn(table, rng);
    mks::engine::draw_turn(table, rng);
    mks::engine::print_table(table);

    mks::engine::draw_burn(table, rng);
    mks::engine::draw_river(table, rng);
    mks::engine::print_table(table);

    table.reset();

    mks::engine::print_table(table);

    return 0;
}
