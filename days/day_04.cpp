#include <algorithm>
#include <istream>
#include <string>
#include <string_view>

#include "aoc/registry.hpp"
#include "aoc/solution.hpp"
#include "helpers/input.h"

namespace {

size_t min_instruction_len(std::string_view input) {
    const auto left = input.find_first_not_of('?');
    if (left == std::string_view::npos)
        return 1;
    input = input.substr(left, input.find_last_not_of('?') - left + 1);

    for (size_t i = 1; i < input.size(); ++i) {
        std::string cls(i, '?');
        bool ok  = true;
        size_t j = 0;
        for (const char c : input) {
            if (c != '?') {
                if (cls[j] == '?') {
                    cls[j] = c;
                } else if (cls[j] != c) {
                    ok = false;
                    break;
                }
            }
            if (++j == i)
                j = 0;
        }
        if (ok)
            return i;
    }
    return input.size();
}

std::string part1(std::istream& input) {
    size_t ans = 0;
    for (const auto& line : aoc::helpers::read_lines(input))
        ans += min_instruction_len(line);
    return std::to_string(ans);
}

std::string part2(std::istream& input) {
    std::string s;
    for (const auto& line : aoc::helpers::read_lines(input))
        s += line;
    return std::to_string(min_instruction_len(s));
}

aoc::Solution solve_day_04(std::istream& input) {
    return aoc::run_parts(input, part1, part2);
}

AOC_REGISTER_DAY(4, solve_day_04)

}  // namespace
