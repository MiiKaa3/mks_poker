#include <iostream>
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

    mks::engine::random rng { 67 };
    for (int i = 0; i < 10; i++) {
        std::cout << rng.next_u32() << " ";  // platform independent, because mt19937 is standardised
    }
    std::cout << std::endl;

    return 0;
}
