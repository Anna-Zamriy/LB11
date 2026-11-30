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
class Between {
    int a, b;
public:
    Between(int a, int b) : a(a), b(b) {}
    bool operator()(int x) const { return a < x && x < b; }
};
int main() {
    const std::vector<int> v{-2, 0, 1, 3, 5, 7, 8};
    const int a = 1, b = 7;
    std::vector<int> f, l;
    // Same predicate, named object versus local closure.
    std::copy_if(v.begin(), v.end(), std::back_inserter(f), Between(a,b));
    std::copy_if(v.begin(), v.end(), std::back_inserter(l),
                 [a,b](int x) { return a < x && x < b; });
    print("Input", v); print("Functor (1,7)", f); print("Lambda (1,7)", l);
    std::cout << "Equal: " << std::boolalpha << (f == l) << '\n';
    std::cout << "Boundaries: " << Between(a,b)(a) << ' ' << Between(a,b)(b) << '\n';
    const std::vector<int> empty;
    std::cout << "Empty count: " << std::count_if(empty.begin(), empty.end(), Between(a,b)) << '\n';
}
