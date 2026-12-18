#include <iostream>
#include <vector>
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

    mks::engine::random rng { 67 };
    for (int i = 0; i < 10; i++) {
        std::cout << rng.next_u32() << " ";  // platform independent, because mt19937 is standardised
    }
    std::cout << std::endl;

    for (int i = 0; i < 10; i++) {
        std::cout << rng.uniform(52) << " ";  // platform independent, because mt19937 is standardised
    }
    std::cout << std::endl;

    std::vector<std::uint32_t> u { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    for (std::size_t i = 0; i < u.size(); i++) { std::cout << u[i] << " "; } std::cout << std::endl;
    rng.shuffle(u);
    for (std::size_t i = 0; i < u.size(); i++) { std::cout << u[i] << " "; } std::cout << std::endl;

    return 0;
}
