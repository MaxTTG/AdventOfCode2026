#include <istream>
#include <list>
#include <map>

#include "aoc/registry.hpp"
#include "aoc/solution.hpp"
#include "helpers/input.h"

namespace {

std::string part1(std::istream& input) {
    auto in = aoc::helpers::read_lines(input);
    std::map<std::string, int> nums;
    for (const auto& n : in) {
        nums[n]++;
    }

    std::vector<std::pair<std::string, int>> best;
    best.reserve(3);

    for (auto& [key, val] : nums) {
        best.emplace_back(key, val);
        if (best.size() > 3) {
            auto min_it =
                std::min_element(best.begin(), best.end(), [](auto& a, auto& b) { return a.second < b.second; });
            best.erase(min_it);
        }
    }

    int a = std::stoi(best[0].first);
    int b = std::stoi(best[1].first);
    int c = std::stoi(best[2].first);
    return std::to_string(a * b * c);
}

std::string part2(std::istream& input) {
    auto in = aoc::helpers::read_lines(input);
    std::map<std::string, int> nums;
    for (const auto& n : in) {
        nums[n]++;
    }

    std::vector<std::pair<std::string, int>> worst;
    worst.reserve(3);

    for (auto& [key, val] : nums) {
        worst.emplace_back(key, val);
        if (worst.size() > 3) {
            auto min_it =
                std::max_element(worst.begin(), worst.end(), [](auto& a, auto& b) { return a.second < b.second; });
            worst.erase(min_it);
        }
    }

    int a = std::stoi(worst[0].first);
    int b = std::stoi(worst[1].first);
    int c = std::stoi(worst[2].first);
    return std::to_string(a * b * c);
}

aoc::Solution solve_day_01(std::istream& input) {
    return aoc::run_parts(input, part1, part2);
}

AOC_REGISTER_DAY(1, solve_day_01)

}  // namespace
