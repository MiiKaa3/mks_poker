#include <iostream>

int main() {
    int a = 1;
    int b = 2;
    int c = a+b;

#ifdef __EMSCRIPTEN__
    std::cout << "Hello WebAssembly!" << std::endl;
#elif defined(NDEBUG)
    std::cout << "Hello Native (Release)!" << std::endl;
#else
    std::cout << "Hello Native (Debug)!" << std::endl;

    int arr[5] = { 0, 1, 2, 3, 4 };
    for (int i = 0; i <= 5; i++) {  // bad code! ASan should spot this...
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
#endif

    std::cout << a << "+" << b << "=" << c << std::endl;

    return 0;
}
