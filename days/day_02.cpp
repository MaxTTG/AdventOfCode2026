#include <istream>
#include <map>

#include "aoc/registry.hpp"
#include "aoc/solution.hpp"
#include "helpers/input.h"

namespace {

std::string part1(std::istream& input) {
    auto in               = aoc::helpers::read_lines(input)[0];
    const std::string way = "roygbv";

    const std::map<char, std::map<char, int>> sm{
        {'r', {{'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}}},
        {'o', {{'r', 5}, {'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}}},
        {'y', {{'r', 4}, {'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3}}},
        {'g', {{'r', 3}, {'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2}}},
        {'b', {{'r', 2}, {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1}}},
        {'v', {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}}},
    };
    int ans    = 0;
    char state = 'r';
    for (const char& c : in) {
        ans += sm.at(state).at(c);
        state = c;
    }

    return std::to_string(ans);
}

std::string part2(std::istream& input) {
    auto in               = aoc::helpers::read_lines(input)[0];
    const std::string way = "roygbv";
    const std::map<char, std::map<char, int>> sm{
        {'r', {{'r', 6}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}}},
        {'o', {{'r', 5}, {'o', 6}, {'y', 1}, {'g', 2}, {'b', 3}, {'v', 4}}},
        {'y', {{'r', 4}, {'o', 5}, {'y', 6}, {'g', 1}, {'b', 2}, {'v', 3}}},
        {'g', {{'r', 3}, {'o', 4}, {'y', 5}, {'g', 6}, {'b', 1}, {'v', 2}}},
        {'b', {{'r', 2}, {'o', 3}, {'y', 4}, {'g', 5}, {'b', 6}, {'v', 1}}},
        {'v', {{'r', 1}, {'o', 2}, {'y', 3}, {'g', 4}, {'b', 5}, {'v', 6}}},
    };
    std::map<char, int> cnt;
    for (char c : in)
        cnt[c]++;

    char state    = 'r';
    long long ans = 0;

    for (size_t i = 0; i < in.size(); ++i) {
        char bestCol = 0;
        int bestDist = -1;
        for (char col : way) {
            if (cnt[col] == 0)
                continue;
            int d = sm.at(state).at(col);
            if (d > bestDist) {
                bestDist = d;
                bestCol  = col;
            }
        }

        if (bestCol == 0)
            break;

        ans += bestDist;
        cnt[bestCol]--;
        state = bestCol;
    }

    return std::to_string(ans);
}

aoc::Solution solve_day_02(std::istream& input) {
    return aoc::run_parts(input, part1, part2);
}

AOC_REGISTER_DAY(2, solve_day_02)

}  // namespace
