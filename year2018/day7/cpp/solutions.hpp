#ifndef _YEAR2018_DAY7_CPP_H_
#define _YEAR2018_DAY7_CPP_H_

#include <string>

namespace year2018 {

namespace day7 {

std::string solve_part1(const std::string &input_string);

std::string solve_part2(const std::string &input_string,
                        size_t const workers = 5, int32_t const base = 60);

}  // namespace day7

}  // namespace year2018

#endif
