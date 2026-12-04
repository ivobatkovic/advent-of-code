#include <gtest/gtest.h>

#include <string>
#include <tuple>

#include "utils/utils.hpp"
#include "year2026/day3/cpp/solutions.hpp"

using std::string;

namespace year2026 {

namespace day3 {

class TestYear2026Day3PartOne
    : public ::testing::TestWithParam<std::tuple<string, string>> {};

TEST_P(TestYear2026Day3PartOne, PartOne) {
    auto param = GetParam();
    auto file_name = "year2026/day3/data/" + std::get<0>(param);
    auto output = std::get<1>(param);
    EXPECT_EQ(output, day3::solve_part1(utils::read_file_to_string(file_name)));
}

INSTANTIATE_TEST_SUITE_P(
    PartOne, TestYear2026Day3PartOne,
    ::testing::Values(std::make_tuple("test_input0.txt", "1"),
                      std::make_tuple("test_input1.txt", "1"),
                      std::make_tuple("test_input2.txt", "1"),
                      std::make_tuple("test_input3.txt", "1"),
                      std::make_tuple("test_input4.txt", "2"),
                      std::make_tuple("test_input5.txt", "2"),
                      std::make_tuple("test_input6.txt", "2"),
                      std::make_tuple("test_input7.txt", "2"),
                      std::make_tuple("test_input8.txt", "5"),
                      std::make_tuple("test_input9.txt", "30")));

class TestYear2026Day3PartTwo
    : public ::testing::TestWithParam<std::tuple<string, string>> {};

TEST_P(TestYear2026Day3PartTwo, PartTwo) {
    auto param = GetParam();
    auto file_name = "year2026/day3/data/" + std::get<0>(param);
    auto output = std::get<1>(param);
    EXPECT_EQ(output, day3::solve_part2(utils::read_file_to_string(file_name)));
}

INSTANTIATE_TEST_SUITE_P(
    PartTwo, TestYear2026Day3PartTwo,
    ::testing::Values(std::make_tuple("test_input0.txt", "1"),
                      std::make_tuple("test_input10.txt", "1"),
                      std::make_tuple("test_input11.txt", "1"),
                      std::make_tuple("test_input12.txt", "1"),
                      std::make_tuple("test_input13.txt", "6"),
                      std::make_tuple("test_input14.txt", "6"),
                      std::make_tuple("test_input15.txt", "5"),
                      std::make_tuple("test_input16.txt", "196")));

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

}  // namespace day3

}  // namespace year2026
