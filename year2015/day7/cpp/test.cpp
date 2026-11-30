#include <gtest/gtest.h>

#include <iostream>
#include <string>
#include <tuple>
#include <utility>

#include "utils/utils.hpp"
#include "year2015/day7/cpp/solutions.hpp"

using std::pair;
using std::string;
using std::vector;

namespace year2015 {

namespace day7 {

class TestYear2015Day7PartOne
    : public ::testing::TestWithParam<
          std::tuple<string, vector<pair<string, string>>>> {};

TEST_P(TestYear2015Day7PartOne, PartOne) {
    auto param = GetParam();
    auto file_name = "year2015/day7/data/" + std::get<0>(param);

    for (auto const &[key, output] : std::get<1>(param)) {
        EXPECT_EQ(output, day7::solve_part1(
                              utils::read_file_to_string(file_name), key));
    }
}

INSTANTIATE_TEST_SUITE_P(PartOne, TestYear2015Day7PartOne,
                         ::testing::Values(std::make_tuple(
                             "test_input0.txt",
                             vector<pair<string, string>>{{"d", "72"},
                                                          {"e", "507"},
                                                          {"f", "492"},
                                                          {"g", "114"},
                                                          {"h", "65412"},
                                                          {"i", "65079"},
                                                          {"x", "123"},
                                                          {"y", "456"}})));

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

}  // namespace day7

}  // namespace year2015
