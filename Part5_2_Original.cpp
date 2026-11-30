#include <iostream>
int main() {
    int k = 2;
    auto byValue = [k](int x){ return x*k; };
    auto byRef = [&k](int x){ return x*k; };
    k = 10;
    // Value capture retains 2; reference capture sees 10. Both are valid.
    std::cout << byValue(3) << ' ' << byRef(3) << '\n';
}
