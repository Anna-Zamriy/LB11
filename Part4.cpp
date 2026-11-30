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
std::vector<int> sortedDistinct(const std::vector<int>& v) {
    auto copy = v;
    std::sort(copy.begin(), copy.end());
    copy.erase(std::unique(copy.begin(), copy.end()), copy.end());
    return copy;
}
// Widen before multiplication to handle every 32-bit int.
std::int64_t square(int x) { return std::int64_t{x} * x; }
std::vector<std::int64_t> classic(const std::vector<int>& v) {
    const auto unique = sortedDistinct(v);
    std::vector<std::int64_t> out;
    std::transform(unique.begin(), unique.end(), std::back_inserter(out), square);
    return out;
}
std::vector<std::int64_t> rangesVersion(const std::vector<int>& v) {
    // Materialize a separate container for sorting and deduplication.
    auto unique = v;
    std::ranges::sort(unique);
    auto tail = std::ranges::unique(unique);
    unique.erase(tail.begin(), tail.end());
    // No filter predicate is needed: unique already removes duplicates.
    auto view = unique | std::views::transform(square);
    // Lazy transformation is evaluated while copying the view.
    std::vector<std::int64_t> out;
    std::ranges::copy(view, std::back_inserter(out));
    return out;
}
int main() {
    const std::vector<int> v{5, -2, 3, 0, 8, 5, -2, 1, 4, 2};
    print("Input", v); print("Sorted distinct", sortedDistinct(v));
    auto a = classic(v), b = rangesVersion(v);
    print("STL", a); print("Ranges", b);
    std::cout << "Equal: " << std::boolalpha << (a == b) << '\n';
    print("Empty STL", classic({})); print("Empty ranges", rangesVersion({}));
    print("Original", v);
}
