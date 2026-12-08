#include <istream>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "aoc/registry.hpp"
#include "aoc/solution.hpp"
#include "helpers/parse.h"
#include "helpers/point.h"

namespace {

using Point = aoc::helpers::Point;

bool is_coord(const std::string& s) {
    return !s.empty() && (s[0] == '+' || s[0] == '-' || std::isdigit(s[0])) && s.find(',') != std::string::npos;
}

std::optional<Point> parse_coord(const std::string& s) {
    auto pos = s.find(',');
    if (pos == std::string::npos)
        return std::nullopt;
    try {
        return Point{std::stoi(s.substr(0, pos)), std::stoi(s.substr(pos + 1))};
    } catch (...) {
        return std::nullopt;
    }
}

struct LinearEq {
    std::map<std::string, long long> coeffs;
    long long rhs = 0;
};

std::optional<std::unordered_map<std::string, long long>> solve_system(const std::vector<LinearEq>& eqs,
                                                                       const std::vector<std::string>& vars) {
    int n = vars.size(), m = eqs.size();
    if (n == 0)
        return std::unordered_map<std::string, long long>{};

    std::unordered_map<std::string, int> var_idx;
    for (int i = 0; i < n; ++i)
        var_idx[vars[i]] = i;

    std::vector<std::vector<double>> mat(m, std::vector<double>(n + 1, 0.0));

    for (int i = 0; i < m; ++i) {
        for (const auto& [var, c] : eqs[i].coeffs)
            if (auto it = var_idx.find(var); it != var_idx.end())
                mat[i][it->second] = static_cast<double>(c);
        mat[i][n] = static_cast<double>(eqs[i].rhs);
    }

    int row = 0;
    for (int col = 0; col < n && row < m; ++col) {
        int pivot      = -1;
        double max_val = 1e-9;
        for (int i = row; i < m; ++i) {
            if (std::abs(mat[i][col]) > max_val) {
                max_val = std::abs(mat[i][col]);
                pivot   = i;
            }
        }
        if (pivot == -1)
            continue;

        std::swap(mat[row], mat[pivot]);
        double div = mat[row][col];
        for (int j = col; j <= n; ++j)
            mat[row][j] /= div;

        for (int i = 0; i < m; ++i) {
            if (i != row && std::abs(mat[i][col]) > 1e-9) {
                double factor = mat[i][col];
                for (int j = col; j <= n; ++j)
                    mat[i][j] -= factor * mat[row][j];
            }
        }
        ++row;
    }

    std::unordered_map<std::string, long long> sol;
    for (int i = 0; i < row; ++i) {
        int pivot_col  = -1;
        bool is_solved = true;
        for (int j = 0; j < n; ++j) {
            if (std::abs(mat[i][j]) > 1e-6) {
                if (pivot_col == -1)
                    pivot_col = j;
                else {
                    is_solved = false;
                    break;
                }
            }
        }
        if (pivot_col != -1 && is_solved && std::abs(mat[i][pivot_col] - 1.0) < 1e-6) {
            sol[vars[pivot_col]] = std::llround(mat[i][n]);
        }
    }
    return sol;
}

std::optional<Point> solve_graph(std::istream& input, const std::string& target) {
    auto in = aoc::helpers::read_words(input);
    std::unordered_map<std::string, Point> fixed_coords;
    std::vector<LinearEq> eqs_x, eqs_y;
    std::unordered_set<std::string> all_points;

    auto add_offset = [&](const std::string& name, const std::string& from, Point off) {
        all_points.insert({name, from});
        eqs_x.push_back({{{name, 1}, {from, -1}}, off.x});
        eqs_y.push_back({{{name, 1}, {from, -1}}, off.y});
    };

    auto add_midpoint = [&](const std::string& mid, const std::string& d1, const std::string& d2) {
        all_points.insert({mid, d1, d2});
        eqs_x.push_back({{{mid, 2}, {d1, -1}, {d2, -1}}, 0});
        eqs_y.push_back({{{mid, 2}, {d1, -1}, {d2, -1}}, 0});
    };

    for (const auto& w : in) {
        if (w.size() < 3)
            continue;
        const auto& name = w[0];

        int coord_idx = -1;
        for (int i = 1; i < static_cast<int>(w.size()); ++i) {
            if (is_coord(w[i])) {
                coord_idx = i;
                break;
            }
        }

        auto it_between = std::find(w.begin(), w.end(), "between");
        auto it_and     = std::find(w.begin(), w.end(), "and");
        auto it_at      = std::find(w.begin(), w.end(), "at");

        if (it_between != w.end() && it_and != w.end() && it_between < it_and && it_and + 1 != w.end()) {
            add_midpoint(name, *(it_between + 1), *(it_and + 1));
        } else if (coord_idx != -1) {
            auto coord = parse_coord(w[coord_idx]);
            if (!coord)
                continue;

            auto it_from = std::find(w.begin() + coord_idx, w.end(), "from");
            auto it_of   = std::find(w.begin() + coord_idx, w.end(), "of");
            auto it_ref  = (it_from != w.end()) ? it_from : it_of;

            if (it_ref != w.end() && it_ref + 1 != w.end()) {
                add_offset(name, *(it_ref + 1), *coord);
            } else if (it_at != w.end() && it_at + 1 == w.begin() + coord_idx) {
                fixed_coords[name] = *coord;
                all_points.insert(name);
            }
        } else if (it_at != w.end() && it_at + 1 != w.end() && !is_coord(*(it_at + 1))) {
            add_offset(name, *(it_at + 1), {0, 0});
        }
    }

    for (const auto& [name, p] : fixed_coords) {
        eqs_x.push_back({{{name, 1}}, p.x});
        eqs_y.push_back({{{name, 1}}, p.y});
    }

    std::vector<std::string> vars(all_points.begin(), all_points.end());
    auto sol_x = solve_system(eqs_x, vars);
    auto sol_y = solve_system(eqs_y, vars);

    if (sol_x && sol_y) {
        if (auto it_x = sol_x->find(target); it_x != sol_x->end())
            if (auto it_y = sol_y->find(target); it_y != sol_y->end())
                return Point{static_cast<int>(it_x->second), static_cast<int>(it_y->second)};
    }
    return std::nullopt;
}

std::string format_result(const std::optional<Point>& res) {
    if (res)
        return std::to_string(res->x) + "," + std::to_string(res->y);
    return "not resolved";
}

std::string part1(std::istream& input) {
    return format_result(solve_graph(input, "SHOVEL"));
}

std::string part2(std::istream& input) {
    return format_result(solve_graph(input, "X"));
}

aoc::Solution solve_day_07(std::istream& input) {
    return aoc::run_parts(input, part1, part2);
}

AOC_REGISTER_DAY(7, solve_day_07)

}  // namespace
