#include <istream>

#include "aoc/registry.hpp"
#include "aoc/solution.hpp"
#include "helpers/input.h"

namespace {

std::string part1(std::istream& input) {
    const auto in  = aoc::helpers::read_lines(input);
    const size_t H = in.size(), W = in[0].size();

    int ans    = 0;
    auto count = [&](size_t l, size_t r) {
        const size_t s = r - l;
        for (size_t y = 0; y + s < H; ++y)
            if (in[y][l] == '#' && in[y][r] == '#' && in[y + s][l] == '#' && in[y + s][r] == '#')
                ++ans;
    };

    for (size_t i = 0; i + 1 < W; ++i)
        for (size_t j = 0; j <= std::min(i, W - i - 2); ++j)
            count(i - j, i + j + 1);

    for (size_t i = 1; i + 1 < W; ++i)
        for (size_t j = 0; j <= std::min(i - 1, W - i - 2); ++j)
            count(i - j - 1, i + j + 1);

    return std::to_string(ans);
}

std::string part2(std::istream& input) {
    const auto in = aoc::helpers::read_lines(input);
    const int H   = in.size();
    const int W   = in[0].size();
    const int S   = std::min(W, H);

    long long ans = 0;
    for (int a = 1; a < S; ++a)
        for (int b = 0; a + b < S; ++b)
            for (int y = 0; y + a + b < H; ++y)
                for (int x = b; x + a < W; ++x)
                    if (in[y][x] == '#' && in[y + b][x + a] == '#' && in[y + b + a][x + a - b] == '#' &&
                        in[y + a][x - b] == '#')
                        ++ans;
    return std::to_string(ans);
}

aoc::Solution solve_day_03(std::istream& input) {
    return aoc::run_parts(input, part1, part2);
}

AOC_REGISTER_DAY(3, solve_day_03)

}  // namespace
