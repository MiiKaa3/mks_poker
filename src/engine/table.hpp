#ifndef MKS_POKER_TABLE_HPP
#define MKS_POKER_TABLE_HPP

#include <array>
#include <cstdint>
#include "engine/cards.hpp"
#include "engine/random.hpp"

namespace mks::engine {

template <std::size_t N>
struct Table {
    std::uint64_t deck { construct_deck() };
    std::array<std::uint64_t, 3> board { };
    std::uint64_t burn { 0 };
    std::array<std::uint64_t, N> player {};

    void reset() {
        deck = construct_deck();
        board[0] = std::uint64_t{0};
        board[1] = std::uint64_t{0};
        board[2] = std::uint64_t{0};
        burn = std::uint64_t{0};
        for (size_t i = 0; i < N; ++i) {
            player[i] = std::uint64_t{0};
        }
    }
};

template <std::size_t N>
void print_table(Table<N> table, std::ostream& out = std::cout) {
    out << "Deck    : "; print_cards(table.deck, out); out << std::endl;
    out << "Board   : ";
        print_cards(table.board[0], out);
        print_cards(table.board[1], out);
        print_cards(table.board[2], out);
        out << std::endl;
    out << "Burn    : "; print_cards(table.burn, out); out << std::endl;
    for(size_t i = 0; i < N; ++i) {
        out << "Player " << i + 1 << ": "; 
        print_cards(table.player[i], out);
        out << std::endl;
    }
    out << "----------------------------------------" << std::endl;
}

template <std::size_t N>
std::uint64_t draw_player(Table<N>& table, std::uint64_t p, Random& rng) {
    return draw(table.deck, table.player[p], rng.uniform(std::popcount(table.deck)));
}

template <std::size_t N>
std::uint64_t draw_burn(Table<N>& table, Random& rng) {
    return draw(table.deck, table.burn, rng.uniform(std::popcount(table.deck)));
}

template <std::size_t N>
std::uint64_t draw_flop(Table<N>& table, Random& rng) {
    std::uint64_t flop { 0 };
    flop |= draw(table.deck, table.board[0], rng.uniform(std::popcount(table.deck)));
    flop |= draw(table.deck, table.board[0], rng.uniform(std::popcount(table.deck)));
    flop |= draw(table.deck, table.board[0], rng.uniform(std::popcount(table.deck)));
    return flop;
}

template <std::size_t N>
std::uint64_t draw_turn(Table<N>& table, Random& rng) {
    return draw(table.deck, table.board[1], rng.uniform(std::popcount(table.deck)));
}

template <std::size_t N>
std::uint64_t draw_river(Table<N>& table, Random& rng) {
    return draw(table.deck, table.board[2], rng.uniform(std::popcount(table.deck)));
}

}

#endif  // MKS_POKER_TABLE_HPP
