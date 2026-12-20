#ifndef MKS_POKER_RANDOM_HPP
#define MKS_POKER_RANDOM_HPP

#include <cassert>
#include <cstdint>
#include <iterator>
#include <limits>
#include <random>
#include <ranges>

namespace mks::engine {

class random {
public:
    explicit random(std::uint64_t seed);
    std::uint64_t seed() const { return initial_seed; }
    std::uint32_t next_u32();
    std::uint32_t uniform(std::uint32_t n);

    template <std::ranges::random_access_range R> requires std::ranges::sized_range<R> && std::permutable<std::ranges::iterator_t<R>>
    void shuffle(R&& range) {
        using diff_t = std::ranges::range_difference_t<R>;

        const auto n = std::ranges::size(range);
        assert(n <= std::numeric_limits<std::uint32_t>::max());

        auto first = std::ranges::begin(range);
        for (std::size_t i = n; i > 1; --i) {
            const std::uint32_t j = uniform(static_cast<std::uint32_t>(i));
            std::ranges::iter_swap(first + static_cast<diff_t>(i - 1), first + static_cast<diff_t>(j));
        }
    }
private:
    std::uint64_t initial_seed;
    std::mt19937 gen;
};

}

#endif  // MKS_POKER_RANDOM_HPP
