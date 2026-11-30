#include "year2019/day7/cpp/solutions.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "utils/utils.hpp"
#include "year2019/day5/cpp/solutions.hpp"

namespace year2019 {

namespace day7 {

using namespace std;
using program_type = day5::input_type;
using input_type = vector<program_type>;

static input_type transform_input(const string &input_string) {
    input_type output{};
    for (auto const &line : utils::split_string<string>(input_string, "\n")) {
        output.push_back(
            utils::regex_find_all<int32_t>(line, boost::regex("-?\\d+")));
    }
    return output;
}

int32_t get_maximum_thrust(program_type const &program) {
    array<int32_t, 5U> phases{0, 1, 2, 3, 4};

    int32_t max_thrust{};

    do {
        std::array<day5::Intcode, 5U> intcodes{
            day5::Intcode(program, {phases.at(0U)}),
            day5::Intcode(program, {phases.at(1U)}),
            day5::Intcode(program, {phases.at(2U)}),
            day5::Intcode(program, {phases.at(3U)}),
            day5::Intcode(program, {phases.at(4U)})};

        int32_t thrust = 0;

        for (auto &intcode : intcodes) {
            thrust = intcode(day5::input_type{thrust}).second;
        }
        max_thrust = max(max_thrust, thrust);

    } while (std::next_permutation(phases.begin(), phases.end()));
    return max_thrust;
}

std::string solve_part1(const string &input_string) {
    auto const &programs = transform_input(input_string);

    int32_t output{};

    for (auto const &program : programs) {
        output += get_maximum_thrust(program);
    }

    return to_string(output);
}

int32_t get_maximum_feedback_thrust(program_type const &program) {
    array<int32_t, 5U> phases{5, 6, 7, 8, 9};

    int32_t max_thrust{};

    do {
        std::array<day5::Intcode, 5U> intcodes{
            day5::Intcode(program, {phases.at(0U)}),
            day5::Intcode(program, {phases.at(1U)}),
            day5::Intcode(program, {phases.at(2U)}),
            day5::Intcode(program, {phases.at(3U)}),
            day5::Intcode(program, {phases.at(4U)})};

        bool terminated{};
        int32_t thrust = 0;
        while (!terminated)
            for (auto &intcode : intcodes) {
                std::tie(terminated, thrust) =
                    intcode(day5::input_type{thrust});
            }
        max_thrust = max(max_thrust, thrust);

    } while (std::next_permutation(phases.begin(), phases.end()));
    return max_thrust;
}

std::string solve_part2(const string &input_string) {
    auto const &programs = transform_input(input_string);

    int32_t output{};

    for (auto const &program : programs) {
        output += get_maximum_feedback_thrust(program);
    }

    return to_string(output);
}

}  // namespace day7

}  // namespace year2019
