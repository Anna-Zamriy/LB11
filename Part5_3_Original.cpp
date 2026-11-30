#include <algorithm>
#include <iostream>
#include <ranges>
#include <vector>
std::vector<int> make() { return {3,1,4}; }
int main() {
    // Temporary vector is not a borrowed range; result is ranges::dangling.
    auto it = std::ranges::max_element(make());
    std::cout << *it << '\n'; // Intentional compile error.
}
