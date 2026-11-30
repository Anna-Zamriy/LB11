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
std::vector<int> distinctStable(const std::vector<int>& v) {
    std::unordered_set<int> seen;
    std::vector<int> out;
    // Local state only; preserve first occurrence order.
    for (int x : v) if (seen.insert(x).second) out.push_back(x);
    return out;
}
int main() {
    const std::vector<int> v{5, -2, 3, 0, 8, 5, -2, 1, 4};
    const auto before = v;
    print("Before", v); print("Distinct", distinctStable(v));
    print("After", v); print("Empty", distinctStable({}));
    std::cout << "Unchanged: " << std::boolalpha << (before == v) << '\n';
}
