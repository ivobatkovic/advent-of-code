#include "year2021/day7/cpp/solutions.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_map>
#include <vector>

#include "utils/utils.hpp"

namespace year2021 {

namespace day7 {

using namespace std;
using input_type = unordered_map<int32_t, int32_t>;

static input_type transform_input(const string &input_string) {
    input_type count{};
    for (auto const &x :
         utils::regex_find_all<int32_t>(input_string, boost::regex("\\d+"))) {
        count[x]++;
    }
    return count;
}

int32_t compute(int32_t pos, input_type const &count,
                bool const part_two = false) {
    int32_t fuel{};
    for (auto const &[key, value] : count) {
        int32_t offset = abs(pos - key);
        fuel += (part_two) ? value * offset * (offset + 1) / 2 : value * offset;
    }
    return fuel;
}

std::string solve_part1(const string &input_string) {
    auto input = transform_input(input_string);

    int32_t max_pos = std::max_element(input.begin(), input.end(),
                                       [](auto const &lhs, auto const &rhs) {
                                           return lhs.first < rhs.first;
                                       })
                          ->first;

    int32_t output{numeric_limits<int32_t>::max()};

    for (int32_t i{0U}; i < max_pos; ++i)
        output = min(output, compute(i, input));

    return to_string(output);
}

std::string solve_part2(const string &input_string) {
    auto input = transform_input(input_string);

    int32_t max_pos = std::max_element(input.begin(), input.end(),
                                       [](auto const &lhs, auto const &rhs) {
                                           return lhs.first < rhs.first;
                                       })
                          ->first;

    int32_t output{numeric_limits<int32_t>::max()};

    for (int32_t i{0U}; i < max_pos; ++i)
        output = min(output, compute(i, input, true));

    return to_string(output);
}

}  // namespace day7

}  // namespace year2021
