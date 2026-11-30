#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    std::vector<int> v{1,-2,3,-4,5};
    // remove_if moves retained elements but does not resize the vector.
    // The tail is valid but its values are unspecified.
    std::remove_if(v.begin(), v.end(), [](int x){ return x < 0; });
    std::cout << v.size() << '\n';
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
}
