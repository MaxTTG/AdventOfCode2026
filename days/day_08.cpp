#include <istream>

#include "aoc/registry.hpp"
#include "aoc/solution.hpp"
#include "helpers/parse.h"

namespace {

std::string calcPass(const std::string& seed, uint64_t start, uint64_t length) {
    --start;  // to 0-index
    std::string result;
    result.reserve(length);

    for (uint64_t i = 0; i < length; ++i) {
        uint64_t idx = start + i;

        while (idx >= seed.length()) {
            uint64_t diff = idx - seed.length();
            uint64_t N    = static_cast<uint64_t>((1.0 + std::sqrt(1.0 + 8.0 * diff)) / 2.0);

            if (N * (N - 1) / 2 > diff)
                --N;
            if (N * (N + 1) / 2 <= diff)
                ++N;

            uint64_t k = diff - (N - 1) * N / 2;
            idx        = 2 * (N - 1) - k;
        }

        result += seed[static_cast<size_t>(idx)];
    }

    return result;
}

std::string part1(std::istream& input) {
    auto in          = aoc::helpers::read_words(input);
    std::string seed = in[0][1];
    int passStart    = std::stoi(in[1][2]);
    int passLength   = std::stoi(in[2][2]);

    return calcPass(seed, passStart, passLength);
}

std::string part2(std::istream& input) {
    auto in             = aoc::helpers::read_words(input);
    std::string seed    = in[0][1];
    uint64_t passStart  = std::stoi(in[1][2]) + 100000000000000ULL;
    uint64_t passLength = std::stoi(in[2][2]);

    return calcPass(seed, passStart, passLength);
}

aoc::Solution solve_day_08(std::istream& input) {
    return aoc::run_parts(input, part1, part2);
}

AOC_REGISTER_DAY(8, solve_day_08)

}  // namespace
