#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <print>
#include <unordered_map>
#include <utility>
#include <data.hpp>

constexpr auto SORT_MOST = [](const auto& a, const auto& b) { return a.second > b.second; };
constexpr auto SORT_LEAST = [](const auto& a, const auto& b) { return a.second < b.second; };

int main() {
    // all values found <val, count>
    std::unordered_map<uint16_t, size_t> all = {};

    // the 3 common values <val, count>
    std::array<std::pair<std::optional<uint16_t>, size_t>, 3> most = {};
    std::array<std::pair<std::optional<uint16_t>, size_t>, 3> least = {};

    // gather all values
    for (const uint16_t& val : data) all[val]++;

    // sort the values
    auto mrange = std::ranges::partial_sort_copy(all, most, SORT_MOST);
    auto lrange = std::ranges::partial_sort_copy(all, least, SORT_LEAST);

    // calculate the final result
    size_t acc[2] = {1, 1};
    for (const auto& [val, _] : std::ranges::subrange(most.begin(), mrange.out)) acc[0] *= val.value();
    for (const auto& [val, _] : std::ranges::subrange(least.begin(), lrange.out)) acc[1] *= val.value();

    std::println("Result: {}", acc);
}
