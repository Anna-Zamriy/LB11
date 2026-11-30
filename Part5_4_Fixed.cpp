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
template<std::ranges::input_range R>
std::optional<double> average(R&& r) {
    // Forwarding reference accepts non-const views without copying.
    // Accumulate sum and count in one traversal (C++23 fold not required).
    auto common = std::views::common(r);
    auto [sum,n] = std::accumulate(common.begin(), common.end(),
        std::pair<double,std::size_t>{0.0,0},
        [](auto acc, auto x) { return std::pair{acc.first + x, acc.second + 1}; });
    if (!n) return std::nullopt;
    return sum / static_cast<double>(n);
}
int main() {
    auto r = std::views::iota(1,31)
        | std::views::filter([](int x){ return x%3 == 0; })
        | std::views::transform([](int x){ return x*x; });
    if (auto a = average(r)) std::cout << "Average: " << *a << '\n';
    const std::vector<int> empty;
    std::cout << "Empty: " << (average(empty) ? "value" : "nullopt") << '\n';
}
