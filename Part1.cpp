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
std::vector<int> even(const std::vector<int>& v) {
    std::vector<int> out;
    // copy_if selects even elements without modifying the source.
    std::copy_if(v.begin(), v.end(), std::back_inserter(out),
                 [](int x) { return x % 2 == 0; });
    return out;
}
int main() {
    const std::vector<int> v{5, -2, 3, 0, 8, 5, -2, 1, 4};
    print("Input", v);
    print("Even", even(v));
    print("Empty", even({}));
}
