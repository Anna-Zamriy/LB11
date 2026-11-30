#include <algorithm>
#include <iostream>
#include <vector>
#include <iterator>
#include <ranges>
#include <optional>
#include <numeric>
#include <unordered_set>
#include <cstdint>
#include <utility>
#include <string_view>

template<class R> void print(std::string_view label, R&& r) {
    std::cout << label << ": [ ";
    std::for_each(r.begin(), r.end(), [](auto x) { std::cout << x << ' '; });
    std::cout << "]\n";
}
int main() {
    std::vector<int> v{1,-2,3,-4,5};
    // erase physically removes the tail returned by remove_if.
    v.erase(std::remove_if(v.begin(), v.end(), [](int x){ return x < 0; }), v.end());
    std::cout << "Size: " << v.size() << '\n'; print("Result", v);
}
