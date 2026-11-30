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
std::vector<int> make() { return {3,1,4}; }
std::optional<int> maximum(const std::vector<int>& v) {
    auto it = std::ranges::max_element(v);
    if (it == v.end()) return std::nullopt;
    return *it;
}
int main() {
    // Named vector remains alive while its iterator is used.
    const auto v = make();
    if (auto m = maximum(v)) std::cout << "Maximum: " << *m << '\n';
    std::cout << "Empty: " << (maximum({}) ? "value" : "nullopt") << '\n';
}
