#include "year2023/day7/cpp/solutions.hpp"

#include <string>
#include <unordered_map>
#include <vector>

#include "utils/utils.hpp"

namespace year2023 {

namespace day7 {

using namespace std;
using input_type = vector<pair<string, size_t>>;

static input_type transform_input(const string &input_string) {
    input_type cards{};

    for (auto const &line : utils::split_string<string>(input_string, "\n")) {
        auto const split = utils::split_string<string>(line, " ");
        cards.push_back({split.front(), std::stoul(split.back())});
    }
    return cards;
}

size_t encode_part_one(string const &cards) {
    unordered_map<char, size_t> weights{
        {'2', 0}, {'3', 1}, {'4', 2}, {'5', 3},  {'6', 4},  {'7', 6},  {'8', 6},
        {'9', 7}, {'T', 8}, {'J', 9}, {'Q', 10}, {'K', 11}, {'A', 12},
    };

    size_t value{};
    for (auto const &card : cards) {
        value = (value << 4) | weights[card];
    }
    return value;
}

size_t rank_cards(string const &cards) {
    unordered_map<char, size_t> counts{};
    for (auto const &chr : cards) {
        ++counts[chr];
    }
    auto [min_it, max_it] = minmax_element(
        counts.begin(), counts.end(),
        [](auto const &a, auto const &b) { return a.second < b.second; });

    size_t const min_val{max_it->second};
    size_t const max_val{max_it->second};

    if (max_val == 5U)
        return 6U;
    else if (max_val == 4U)
        return 5U;
    else if (max_val == 3U && min_val == 2U)
        return 4U;
    else if (max_val == 3U)
        return 3U;
    else if (max_val == 2U && counts.size() == 3U)
        return 2U;
    else if (max_val == 2U)
        return 1U;
    return 0U;
}

std::string solve_part1(const string &input_string) {
    auto input = transform_input(input_string);

    vector<tuple<size_t, size_t, size_t>> ranking{};
    for (auto const &[cards, value] : input) {
        size_t const rank{rank_cards(cards)};
        ranking.push_back({rank, encode_part_one(cards), value});
    }
    std::sort(ranking.begin(), ranking.end(), [](const auto &a, const auto &b) {
        return std::tie(std::get<0>(a), std::get<1>(a)) <
               std::tie(std::get<0>(b), std::get<1>(b));
    });

    size_t output{};
    for (size_t i{0U}; i < ranking.size(); ++i) {
        output += (i + 1U) * std::get<2U>(ranking.at(i));
    }
    return to_string(output);
}

size_t encode_part_two(string const &cards) {
    unordered_map<char, size_t> weights{
        {'J', 0}, {'2', 1}, {'3', 2}, {'4', 3},  {'5', 4},  {'6', 5},  {'7', 7},
        {'8', 7}, {'9', 8}, {'T', 9}, {'Q', 10}, {'K', 11}, {'A', 12},
    };

    size_t value{};
    for (auto const &card : cards) {
        value = (value << 4) | weights[card];
    }
    return value;
}

size_t rank_cards_part_two(string const &cards) {
    unordered_map<char, size_t> counts{};
    for (auto const &chr : cards) {
        ++counts[chr];
    }
    counts.erase('J');

    if (counts.size() == 0U) return 6U;

    char best_card = max_element(counts.begin(), counts.end(),
                                 [](auto const &a, auto const &b) {
                                     return a.second < b.second;
                                 })
                         ->first;

    string best_cards{cards};
    replace(best_cards.begin(), best_cards.end(), 'J', best_card);
    return rank_cards(best_cards);
}

std::string solve_part2(const string &input_string) {
    auto input = transform_input(input_string);

    vector<tuple<size_t, size_t, size_t>> ranking{};
    for (auto const &[cards, value] : input) {
        size_t const rank{rank_cards_part_two(cards)};
        ranking.push_back({rank, encode_part_two(cards), value});
    }
    std::sort(ranking.begin(), ranking.end(), [](const auto &a, const auto &b) {
        return std::tie(std::get<0>(a), std::get<1>(a)) <
               std::tie(std::get<0>(b), std::get<1>(b));
    });

    size_t output{};
    for (size_t i{0U}; i < ranking.size(); ++i) {
        output += (i + 1U) * std::get<2U>(ranking.at(i));
    }
    return to_string(output);
}

}  // namespace day7

}  // namespace year2023
