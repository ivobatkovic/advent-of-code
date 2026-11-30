#include "year2015/day7/cpp/solutions.hpp"

#include <array>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "utils/utils.hpp"

namespace year2015 {

namespace day7 {

using namespace std;
using input_type = unordered_map<string, vector<string>>;

static input_type transform_input(const string &input_string) {
    input_type mapping{};

    for (auto const &line : utils::split_string<string>(input_string, "\n")) {
        auto const tokens = utils::split_string<string>(line, " ");
        vector<string> operands{};
        std::copy(tokens.begin(), tokens.end() - 2, back_inserter(operands));
        mapping[tokens.back()] = operands;
    }

    return mapping;
}

bool is_digits(const std::string &s) {
    if (s.empty()) return false;
    for (char c : s)
        if (c < '0' || c > '9') return false;
    return true;
}

uint16_t compute(string const &key, input_type const &mapping,
                 unordered_map<string, uint16_t> &values) {
    if (is_digits(key)) {
        return static_cast<uint16_t>(std::stoi(key));
    }

    if (values.contains(key)) {
        return values[key];
    }

    vector<string> const &operands = mapping.at(key);
    size_t op_size{operands.size()};
    uint16_t result{};

    if (op_size == 1U)  // x -> key
    {
        result = compute(operands.front(), mapping, values);
    } else if (op_size == 2U) {  // NOT x -> key
        result = ~compute(operands.back(), mapping, values);
    } else {  // x [AND|OR|LSHIFT|RSHIFT] -> key
        string const &op = operands.at(1U);
        uint16_t const a{compute(operands.front(), mapping, values)};
        uint16_t const b{compute(operands.back(), mapping, values)};
        if (op == "AND") {
            result = a & b;
        } else if (op == "OR") {
            result = a | b;
        } else if (op == "LSHIFT") {
            result = (a << b) & 0xFFFF;
        } else if (op == "RSHIFT") {
            result = (a >> b) & 0xFFFF;
        }
    }

    values[key] = result;
    return result;
}

std::string solve_part1(const string &input_string, std::string const &key) {
    auto mapping = transform_input(input_string);

    unordered_map<string, uint16_t> values{};
    return to_string(compute(key, mapping, values));
}

std::string solve_part2(const string &input_string) {
    auto mapping = transform_input(input_string);

    unordered_map<string, uint16_t> values{};
    values =
        unordered_map<string, uint16_t>{{"b", compute("a", mapping, values)}};
    return to_string(compute("a", mapping, values));
}

}  // namespace day7

}  // namespace year2015
