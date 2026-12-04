#include "year2026/day2/cpp/solutions.hpp"

#include <string>

#include "utils/utils.hpp"

namespace year2026 {

namespace day2 {

using namespace std;
using input_type = string;

static input_type transform_input(const string &input_string) {
    return input_string;
}

std::size_t travel(const string &program) {
    unordered_map<char, size_t> const encodings{{'r', 0}, {'o', 1}, {'y', 2},
                                                {'g', 3}, {'b', 4}, {'v', 5}};

    size_t pos{};
    size_t dist{};

    for (auto const &chr : program) {
        size_t const dst{encodings.at(chr)};
        dist += (dst > pos) ? dst - pos : dst + (encodings.size() - pos);
        pos = dst;
    }
    return dist;
}

std::string solve_part1(const string &input_string) {
    return to_string(travel(transform_input(input_string)));
}

std::string solve_part2(const string &input_string) {
    string program = transform_input(input_string);

    string const order{"rvbgyo"};
    std::sort(program.begin(), program.end(), [&order](char a, char b) {
        return order.find(a) < order.find(b);
    });

    return to_string(travel(program));
}

}  // namespace day2

}  // namespace year2026
