#include "year2020/day7/cpp/solutions.hpp"

#include <deque>
#include <execution>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "utils/utils.hpp"

namespace year2020 {

namespace day7 {

using namespace std;
using parents_type = unordered_map<string, vector<string>>;
using connections_type = unordered_map<string, vector<pair<size_t, string>>>;
using input_type = pair<parents_type, connections_type>;

static input_type transform_input(const string &input_string) {
    static_cast<void>(input_string);

    parents_type parents{};
    connections_type connections{};

    for (auto const &line : utils::split_string<string>(input_string, "\n")) {
        vector<string> bag_and_contents =
            utils::split_string<string>(line, "s contain ");
        assert(bag_and_contents.size() == 2U);

        auto const &bag = bag_and_contents.front();
        auto const &contents = bag_and_contents.back();

        auto const matches = utils::regex_find_all<string>(
            contents, boost::regex("(\\d+) ([a-z]+ [a-z]+ bag)"));
        for (size_t i{0U}; i < matches.size(); i += 3) {
            connections[bag].push_back({stoi(matches[i + 1]), matches[i + 2]});
            parents[matches[i + 2]].push_back(bag);
        }
    }
    return make_pair(parents, connections);
}

std::string solve_part1(const string &input_string) {
    auto const &[parents, connections] = transform_input(input_string);

    unordered_set<string> visited{};
    std::deque<std::string> queue{};
    queue.push_back("shiny gold bag");

    while (!queue.empty()) {
        auto const bag = queue.front();
        queue.pop_front();

        if (!parents.contains(bag)) {
            continue;
        }

        for (auto const &parent : parents.at(bag)) {
            queue.push_back(parent);
            visited.insert(parent);
        }
    }
    return to_string(visited.size());
}

size_t get_number_of_bags(string const &bag,
                          connections_type const &connections) {
    if (!connections.contains(bag)) {
        return 1U;
    }

    size_t output{1U};
    for (auto const &[value, child] : connections.at(bag)) {
        output += value * get_number_of_bags(child, connections);
    }
    return output;
}

std::string solve_part2(const string &input_string) {
    auto const [parents, connections] = transform_input(input_string);

    return to_string(get_number_of_bags("shiny gold bag", connections) - 1U);
}

}  // namespace day7

}  // namespace year2020
