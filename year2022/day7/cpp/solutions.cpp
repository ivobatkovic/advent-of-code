#include "year2022/day7/cpp/solutions.hpp"

#include <algorithm>
#include <numeric>
#include <string>
#include <unordered_map>
#include <vector>

#include "utils/utils.hpp"

namespace year2022 {

namespace day7 {

using namespace std;
using file_type = pair<string, string>;
using input_type = unordered_map<string, vector<file_type>>;

static input_type transform_input(const string &input_string) {
    input_type tree{};
    vector<string> cwd{};

    for (auto const &line : utils::split_string<string>(input_string, "\n")) {
        if (line.starts_with("$ cd ")) {
            string const folder = line.substr(5);
            if (folder == "/") {
                cwd.clear();
                cwd.push_back("/");
            } else if (folder == "..") {
                cwd.pop_back();
            } else {
                cwd.push_back(folder);
            }
        } else if (line.at(0U) != '$') {
            auto const cwd_string =
                accumulate(cwd.begin(), cwd.end(), std::string{});

            if (!tree.contains(cwd_string)) {
                tree[cwd_string] = vector<file_type>{};
            }
            auto const &split = utils::split_string<string>(line, " ");
            tree[cwd_string].push_back({split.front(), split.back()});
        }
    }

    return tree;
}

size_t compute_directory_size(std::string const cwd, input_type const &tree,
                              unordered_map<string, size_t> &cache) {
    size_t size{0U};
    for (auto const &[first, second] : tree.at(cwd)) {
        if (first == "dir") {
            std::string child = cwd + second;
            size += compute_directory_size(child, tree, cache);
        } else {
            size += std::stoul(first);
        }
    }
    cache[cwd] = size;
    return size;
}

unordered_map<string, size_t> compute_directory_sizes(input_type const &tree) {
    unordered_map<string, size_t> directory_sizes{};
    compute_directory_size("/", tree, directory_sizes);
    return directory_sizes;
}

string solve_part1(const string &input_string) {
    auto input = compute_directory_sizes(transform_input(input_string));

    size_t size{};
    for (auto const &[key, value] : input) {
        size += (value <= 100000) ? value : 0U;
    }
    return to_string(size);
}

string solve_part2(const string &input_string) {
    auto input = compute_directory_sizes(transform_input(input_string));

    size_t free_space{30000000 - (70000000 - input["/"])};

    vector<size_t> sizes{};
    for (auto const &[key, value] : input) {
        if (value >= free_space) {
            sizes.push_back(value);
        }
    }
    return to_string(*min_element(sizes.begin(), sizes.end()));
}

}  // namespace day7

}  // namespace year2022
