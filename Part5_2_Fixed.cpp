#include <iostream>
int main() {
    int k = 2;
    // Explicit argument avoids dependency on mutable external state.
    auto multiply = [](int x, int factor){ return x*factor; };
    const int initial = k;
    k = 10;
    std::cout << multiply(3, initial) << ' ' << multiply(3,k) << '\n';
}
