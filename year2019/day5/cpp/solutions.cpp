#include "year2019/day5/cpp/solutions.hpp"

#include <string>
#include <vector>

#include "utils/utils.hpp"

namespace year2019 {

namespace day5 {

using namespace std;
using input_type = vector<int32_t>;

static input_type transform_input(const string &input_string) {
    return utils::split_string<int32_t>(input_string, ",");
}

Intcode::Intcode(input_type const &program, input_type const &input)
    : memory_{program},
      prog_{program},
      input_{input.crbegin(), input.crend()} {}

pair<bool, int32_t> Intcode::operator()(input_type const &input) {
    input_.reserve(input_.size() + input.size());
    input_.insert(input_.begin(), input.crbegin(), input.crend());

    while (true) {
        auto const &[op, mode1, mode2] = get_opcodes();

        if (op == 99) {
            return {true, output_};
        } else if (op == 1 || op == 2 || op == 7 || op == 8) {
            int32_t const val1 = get_value(i_ + 1U, mode1);
            int32_t const val2 = get_value(i_ + 2U, mode2);
            size_t const dst = static_cast<size_t>(prog_.at(i_ + 3U));

            prog_.at(dst) = operate(op, val1, val2);
            i_ += 4U;
        } else if (op == 3) {
            prog_.at(static_cast<size_t>(prog_.at(i_ + 1U))) = input_.back();
            input_.pop_back();
            i_ += 2U;
        } else if (op == 4) {
            output_ = get_value(i_ + 1, mode1);
            i_ += 2U;
            return {false, output_};
        } else if (op == 5 || op == 6) {
            int32_t const val1 = get_value(i_ + 1U, mode1);
            int32_t const val2 = get_value(i_ + 2U, mode2);
            i_ = static_cast<size_t>(operate(op, val1, val2));
        }
    }
}

void Intcode::reset() {
    prog_ = memory_;
    i_ = 0U;
    output_ = 0;
}

int32_t Intcode::operate(int32_t const op, int32_t const val1,
                         int32_t const val2) {
    if (op == 1)
        return val1 + val2;
    else if (op == 2)
        return val1 * val2;
    else if (op == 5)
        return (val1 != 0) ? val2 : static_cast<int32_t>(i_ + 3U);
    else if (op == 6)
        return (val1 == 0) ? val2 : static_cast<int32_t>(i_ + 3U);
    else if (op == 7)
        return val1 < val2;
    else if (op == 8)
        return val1 == val2;
    else
        return 0;
}

int32_t Intcode::get_value(size_t const offset, int32_t const mode) {
    int32_t val = prog_.at(offset);
    return (mode) ? val : prog_.at(static_cast<size_t>(val));
}
array<int32_t, 3U> Intcode::get_opcodes() {
    int32_t const opcode = prog_.at(i_);
    return {opcode % 100, (opcode / 100) % 10, (opcode / 1000) % 10};
}

std::string solve_part1(const string &input_string) {
    auto input = transform_input(input_string);
    Intcode intcode(input, {1});

    bool terminated{false};
    int32_t output{};
    while (!terminated) {
        std::tie(terminated, output) = intcode();
    }
    return to_string(output);
}

std::string solve_part2(const string &input_string,
                        input_type const &input_list) {
    auto input = transform_input(input_string);
    Intcode intcode(input, input_list);

    bool terminated{false};
    int32_t output{};
    while (!terminated) {
        std::tie(terminated, output) = intcode();
    }
    return to_string(output);
}

}  // namespace day5

}  // namespace year2019
