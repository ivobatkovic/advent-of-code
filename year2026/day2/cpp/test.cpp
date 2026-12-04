#include <gtest/gtest.h>

#include <string>
#include <tuple>

#include "utils/utils.hpp"
#include "year2026/day2/cpp/solutions.hpp"

using std::string;

namespace year2026 {

namespace day2 {

class TestYear2026Day2PartOne
    : public ::testing::TestWithParam<std::tuple<string, string>> {};

TEST_P(TestYear2026Day2PartOne, PartOne) {
    auto param = GetParam();
    auto file_name = "year2026/day2/data/" + std::get<0>(param);
    auto output = std::get<1>(param);
    EXPECT_EQ(output, day2::solve_part1(utils::read_file_to_string(file_name)));
}

INSTANTIATE_TEST_SUITE_P(
    PartOne, TestYear2026Day2PartOne,
    ::testing::Values(std::make_tuple("test_input0.txt", "16"),
                      std::make_tuple("test_input1.txt", "11"),
                      std::make_tuple("test_input2.txt", "30"),
                      std::make_tuple("test_input3.txt", "35")));

class TestYear2026Day2PartTwo
    : public ::testing::TestWithParam<std::tuple<string, string>> {};

TEST_P(TestYear2026Day2PartTwo, PartTwo) {
    auto param = GetParam();
    auto file_name = "year2026/day2/data/" + std::get<0>(param);
    auto output = std::get<1>(param);
    EXPECT_EQ(output, day2::solve_part2(utils::read_file_to_string(file_name)));
}

INSTANTIATE_TEST_SUITE_P(
    PartTwo, TestYear2026Day2PartTwo,
    ::testing::Values(std::make_tuple("test_input4.txt", "33"),
                      std::make_tuple("test_input5.txt", "55"),
                      std::make_tuple("test_input6.txt", "103")));

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

}  // namespace day2

}  // namespace year2026
