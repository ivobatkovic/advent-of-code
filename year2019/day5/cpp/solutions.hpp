#ifndef _YEAR2019_DAY5_CPP_H_
#define _YEAR2019_DAY5_CPP_H_

#include <array>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace year2019 {

namespace day5 {

using input_type = std::vector<int32_t>;

class Intcode {
   public:
    Intcode(input_type const &program, input_type const &input = input_type{});

    std::pair<bool, int32_t> operator()(input_type const &input = input_type{});

    void reset();

   private:
    int32_t operate(int32_t const op, int32_t const val1, int32_t const val2);
    int32_t get_value(size_t const offset, int32_t const mode);
    std::array<int32_t, 3U> get_opcodes();

    input_type memory_;
    input_type prog_;
    input_type input_{};
    std::size_t i_{};
    std::int32_t output_{};
};

std::string solve_part1(const std::string &input_string);

std::string solve_part2(const std::string &input_string,
                        std::vector<int32_t> const &input_list = {5});

}  // namespace day5

}  // namespace year2019

#endif
