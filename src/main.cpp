#include <iostream>

int main() {
    int a = 1;
    int b = 2;
    int c = a+b;

#ifdef __EMSCRIPTEN__
    std::cout << "Hello WebAssembly!" << std::endl;
#else
    std::cout << "Hello Native!" << std::endl;
#endif

    std::cout << a << "+" << b << "=" << c << std::endl;

    return 0;
}
