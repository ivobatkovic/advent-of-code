#include "year2026/day1/cpp/solutions.hpp"

#include <iostream>
#include <string>
#include <vector>

#include "utils/utils.hpp"

namespace year2026 {

namespace day1 {

using namespace std;
using input_type = unordered_map<std::size_t, std::size_t>;

static input_type transform_input(const string &input_string) {
    input_type counts{};
    for (auto const &value : utils::split_string<string>(input_string, "\n")) {
        counts[stoull(value)]++;
    }
    return counts;
}

std::string solve_part1(const string &input_string) {
    auto input = transform_input(input_string);
    vector<std::pair<std::size_t, std::size_t>> entries{input.cbegin(),
                                                        input.cend()};
    sort(entries.begin(), entries.end(),
         [](const auto &a, const auto &b) { return a.second > b.second; });

    size_t output{1U};
    for (std::size_t i{0U}; i < 3U; ++i) {
        output *= entries.at(i).first;
    }

    return to_string(output);
}

std::string solve_part2(const string &input_string) {
    auto input = transform_input(input_string);
    vector<std::pair<std::size_t, std::size_t>> entries{input.cbegin(),
                                                        input.cend()};
    sort(entries.begin(), entries.end(),
         [](const auto &a, const auto &b) { return a.second < b.second; });

    size_t output{1U};
    for (std::size_t i{0U}; i < 3U; ++i) {
        output *= entries.at(i).first;
    }

    return to_string(output);
}

}  // namespace day1

}  // namespace year2026
