#include "year2026/day3/cpp/solutions.hpp"

#include <iostream>
#include <string>
#include <vector>

#include "utils/utils.hpp"

namespace year2026 {

namespace day3 {

using namespace std;

struct Grid {
    size_t num_rows{};
    size_t num_cols{};
    set<pair<int32_t, int32_t>> map{};
};

using input_type = Grid;

static input_type transform_input(const string &input_string) {
    input_type output{};

    auto const &rows = utils::split_string<string>(input_string, "\n");

    int32_t y{};
    for (auto const &row : rows) {
        int32_t x{};

        for (auto const chr : row) {
            if (chr == '#') {
                output.map.insert({x, y});
            }
            ++x;
        }
        ++y;
    }
    output.num_rows = rows.size();
    output.num_cols = rows.front().size();

    return output;
}

size_t compute_squares(pair<int32_t, int32_t> const &pos, Grid const &grid,
                       bool part_two = false) {
    size_t output{};

    auto const &[x, y] = pos;

    int32_t max_dx{static_cast<int32_t>(grid.num_cols) - x};
    int32_t max_dy{(part_two) ? static_cast<int32_t>(grid.num_rows) - y : 1};

    for (int32_t dx{1}; dx < max_dx; ++dx) {
        for (int32_t dy{0}; dy < max_dy; ++dy) {
            bool const valid{grid.map.contains({x + dx, y + dy}) &&
                             grid.map.contains({x - dy, y + dx}) &&
                             grid.map.contains({x + dx - dy, y + dx + dy})};
            output += (valid) ? 1U : 0U;
        }
    }
    return output;
}

std::string solve_part1(const string &input_string) {
    auto grid = transform_input(input_string);

    size_t output{};
    for (auto const &pos : grid.map) {
        output += compute_squares(pos, grid);
    }

    return to_string(output);
}

std::string solve_part2(const string &input_string) {
    auto grid = transform_input(input_string);

    size_t output{};
    for (auto const &pos : grid.map) {
        output += compute_squares(pos, grid, true);
    }

    return to_string(output);
}

}  // namespace day3

}  // namespace year2026
