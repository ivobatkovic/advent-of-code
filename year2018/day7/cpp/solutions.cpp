#include "year2018/day7/cpp/solutions.hpp"

#include <iostream>
#include <numeric>
#include <queue>
#include <ranges>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "utils/utils.hpp"

namespace year2018 {

namespace day7 {

using namespace std;

using map_type = unordered_map<char, vector<char>>;
using input_type = pair<map_type, map_type>;

static input_type transform_input(const string &input_string) {
    map_type connections{}, deps{};

    for (auto const &line : utils::split_string<string>(input_string, "\n")) {
        auto const match =
            utils::regex_find_all<string>(line, boost::regex(" ([A-Z]) "));
        assert(match.size() == 4U);

        char const &parent = match.at(1U).at(0U);
        char const &child = match.at(3U).at(0U);

        connections[parent].push_back(child);
        deps[child].push_back(parent);
    }
    return {connections, deps};
}

std::string solve_part1(const string &input_string) {
    auto const &[connections, deps] = transform_input(input_string);

    std::priority_queue<char, vector<char>, greater<int>> queue;

    for (auto const &[node, _] : connections) {
        if (!deps.contains(node)) {
            queue.push(node);
        }
    }

    unordered_set<char> visited{};
    string output = "";

    while (!queue.empty()) {
        auto const node = queue.top();
        queue.pop();

        visited.insert(node);
        output += node;

        if (!connections.contains(node)) {
            continue;
        }

        for (auto const &child : connections.at(node)) {
            bool ready = std::ranges::all_of(
                deps.at(child),
                [&visited](char const x) { return visited.contains(x); });

            if (ready) {
                queue.push(child);
            }
        }
    }
    return output;
}

std::string solve_part2(const string &input_string, size_t const workers,
                        int32_t const base) {
    auto const &[connections, deps] = transform_input(input_string);

    std::priority_queue<char, vector<char>, greater<char>> available;
    for (auto const &[node, _] : connections) {
        if (!deps.contains(node)) {
            available.push(node);
        }
    }

    std::priority_queue<pair<int32_t, char>, vector<pair<int32_t, char>>,
                        greater<pair<int32_t, char>>>
        running;

    int32_t current_time{};
    unordered_set<char> visited{};
    unordered_set<char> scheduled{};

    while (!available.empty() || !running.empty()) {
        while (!available.empty() and running.size() < workers) {
            auto const node = available.top();
            available.pop();
            int32_t duration = base + node - 'A' + 1;
            running.push({current_time + duration, node});
        }

        auto const [finished_time, finished_node] = running.top();
        running.pop();
        visited.insert(finished_node);

        current_time = finished_time;

        if (!connections.contains(finished_node)) {
            continue;
        }

        for (auto const &child : connections.at(finished_node)) {
            bool ready = std::ranges::all_of(
                deps.at(child),
                [&visited](char const x) { return visited.contains(x); });

            if (ready && !visited.contains(child) &&
                !scheduled.contains(child)) {
                scheduled.insert(child);
                available.push(child);
            }
        }
    }
    return to_string(current_time);
}

}  // namespace day7

}  // namespace year2018
