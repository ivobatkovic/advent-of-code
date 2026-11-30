#include "year2016/day7/cpp/solutions.hpp"

#include <boost/regex.h>

#include <string>
#include <unordered_set>
#include <vector>

#include "utils/utils.hpp"

namespace year2016 {

namespace day7 {

using namespace std;
using ips_type = vector<string>;
using hypernets_type = vector<string>;
using input_type = vector<pair<ips_type, hypernets_type>>;

static input_type transform_input(const string &input_string) {
    input_type output{};

    boost::regex re(R"(\[([^\]]+)\]|([^\[\]]+))");
    for (auto const &line : utils::split_string<string>(input_string, "\n")) {
        ips_type ips{};
        hypernets_type hypernets{};

        auto begin = boost::sregex_iterator(line.begin(), line.end(), re);
        auto end = boost::sregex_iterator();

        for (auto it = begin; it != end; ++it) {
            auto const &match = *it;
            if (match[1].matched) {
                hypernets.push_back(match[1].str());
            }
            if (match[2].matched) {
                ips.push_back(match[2].str());
            }
        }
        output.emplace_back(ips, hypernets);
    }
    return output;
}

bool is_tls(ips_type const &ips, hypernets_type const &hypernets) {
    boost::regex regex(R"((.)((?!\1).)\2\1)");

    for (auto const &hypernet : hypernets) {
        if (utils::regex_find_all<string>(hypernet, regex).size()) {
            return false;
        }
    }

    for (auto const &ip : ips) {
        if (utils::regex_find_all<string>(ip, regex).size()) {
            return true;
        }
    }

    return false;
}

std::string solve_part1(const string &input_string) {
    auto input = transform_input(input_string);

    size_t output{};
    for (auto const &[ips, hypernets] : input) {
        output += is_tls(ips, hypernets);
    }
    return to_string(output);
}

bool is_ssl(ips_type const &ips, hypernets_type const &hypernets) {
    boost::regex regex(R"((?=(.)(.)\1))");

    unordered_set<string> aba{};

    for (auto const &ip : ips) {
        boost::sregex_iterator it(ip.begin(), ip.end(), regex);
        boost::sregex_iterator end;

        for (; it != end; ++it) {
            const auto &m = *it;
            aba.insert(m[1].str() + m[2].str());
        }
    }

    for (auto const &hypernet : hypernets) {
        boost::sregex_iterator it(hypernet.begin(), hypernet.end(), regex);
        boost::sregex_iterator end;

        for (; it != end; ++it) {
            const auto &m = *it;
            if (aba.contains(m[2].str() + m[1].str())) {
                return true;
            }
        }
    }

    return false;
}

std::string solve_part2(const string &input_string) {
    auto input = transform_input(input_string);

    size_t output{};
    for (auto const &[ips, hypernets] : input) {
        output += is_ssl(ips, hypernets);
    }
    return to_string(output);
}

}  // namespace day7

}  // namespace year2016
