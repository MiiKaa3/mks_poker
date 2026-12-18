#include <iostream>
#include <random>
#include "engine/core.hpp"
#include "engine/random.hpp"

int main() {
    
#ifdef __EMSCRIPTEN__
    std::cout << "Hello WebAssembly!" << std::endl;
#elif defined(NDEBUG)
    std::cout << "Hello Native (Release)!" << std::endl;
#else
    std::cout << "Hello Native (Debug)!" << std::endl;
#endif

    std::mt19937 gen(67);
    
    for (int i = 0; i < 10; i++) {
        std::cout << gen() << " ";  // platform independent, because mt19937 is standardised
    }
    std::cout << std::endl;

    std::uniform_int_distribution<int> dist(1, 6);

    for (int i = 0; i < 10; i++) {
        std::cout << dist(gen) << " ";  // platform dependent, because these distribution functions are not standardised!
    }
    std::cout << std::endl << "New day!" << std::endl;

    mks::engine::print_msg("what's up corelib!");
    mks::engine::init(67);

    return 0;
}
