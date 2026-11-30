#include "year2017/day7/cpp/solutions.hpp"

#include <ranges>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "utils/utils.hpp"

namespace year2017 {

namespace day7 {

using namespace std;
using parents_type = std::unordered_map<string, vector<string>>;
using values_type = std::unordered_map<string, int32_t>;
using input_type = pair<parents_type, values_type>;

static input_type transform_input(const string &input_string) {
    parents_type parents{};
    values_type values{};

    boost::regex regex(
        "^([a-z]+)\\s+\\((\\d+)\\)(?:\\s+->\\s+([a-z]+(?:,\\s*[a-z]+)*))?$");

    for (auto const &line : utils::split_string<string>(input_string, "\n")) {
        vector<string> const match = utils::regex_find_all<string>(line, regex);

        string const &parent = match.at(1U);
        int32_t const value = stoi(match.at(2U));

        values[parent] = value;

        for (auto const &child :
             utils::split_string<string>(match.at(3U), ", ")) {
            if (child.size()) {
                parents[parent].push_back(child);
            }
        }
    }
    return {parents, values};
}

string find_top(parents_type const &parents) {
    unordered_set<string> children_set{};

    for (auto const &children : parents | std::views::values) {
        children_set.insert(children.begin(), children.end());
    }

    for (auto const &parent : parents | std::views::keys) {
        if (!children_set.contains(parent)) {
            return parent;
        }
    }
    return "";
}

std::string solve_part1(const string &input_string) {
    auto const [parents, _] = transform_input(input_string);

    return find_top(parents);
}

int32_t compute_value(string const &node, parents_type const &parents,
                      values_type const &values) {
    int32_t output{values.at(node)};

    if (parents.contains(node)) {
        for (auto const &child_node : parents.at(node)) {
            output += compute_value(child_node, parents, values);
        }
    }
    return output;
}

int32_t fix_imbalance(string const node, parents_type const &parents,
                      values_type const &values) {
    auto const &children = parents.at(node);

    vector<int32_t> weights{};
    for (auto const &child : children) {
        weights.push_back(compute_value(child, parents, values));
    }

    string odd_node{};
    std::optional<int32_t> odd_weight;

    for (size_t i{0U}; i < weights.size(); ++i) {
        if (std::count(weights.begin(), weights.end(), weights.at(i)) == 1U) {
            odd_node = children.at(i);
            odd_weight = weights.at(i);
            break;
        }
    }

    int32_t common_weight =
        (weights.at(0U) != odd_weight) ? weights.at(0U) : weights.at(1U);

    if (!odd_weight) {
        return -1;
    } else if (parents.contains(odd_node)) {
        int32_t value = fix_imbalance(odd_node, parents, values);
        if (value != -1) {
            return value;
        }
    }

    return common_weight - odd_weight.value() + values.at(odd_node);
}

std::string solve_part2(const string &input_string) {
    auto const &[parents, values] = transform_input(input_string);
    return to_string(fix_imbalance(find_top(parents), parents, values));
}

}  // namespace day7

}  // namespace year2017
