#include <istream>
#include <map>
#include <queue>
#include <algorithm>

#include "aoc/registry.hpp"
#include "aoc/solution.hpp"
#include "helpers/input.h"
#include "helpers/parse.h"
#include "helpers/point.h"

namespace {

using Graph = std::map<int, std::vector<int>>;

int graph_center(const Graph& g) {
    int best = -1, best_ecc = std::numeric_limits<int>::max();

    for (const auto& [start, _] : g) {
        std::map<int, int> dist{{start, 0}};
        std::queue<int> q;
        q.push(start);
        int ecc = 0;

        while (!q.empty()) {
            const int v = q.front(); q.pop();
            const int d = dist.at(v);
            ecc = std::max(ecc, d);
            if (auto it = g.find(v); it != g.end())
                for (int to : it->second)
                    if (dist.emplace(to, d + 1).second)
                        q.push(to);
        }

        if (dist.size() != g.size()) 
            continue;
        if (ecc < best_ecc) { 
            best_ecc = ecc; 
            best = start; 
        }
    }

    return best;
}

std::map<int, int> bfs(const Graph& g, int src) {
    std::map<int, int> dist{{src, 0}};
    std::queue<int> q;
    q.push(src);
    while (!q.empty()) {
        const int v = q.front();
        q.pop();
        const int d = dist.at(v);
        for (int to : g.at(v))
            if (dist.emplace(to, d + 1).second)
                q.push(to);
    }
    return dist;
}

Graph build_graph(std::istream& input) {
    const auto in = aoc::helpers::parse_grid<std::string>(input, '-');
    Graph graph;
    for (const auto& row : in) {
        const int from = std::stoi(row[0]);
        std::istringstream ss(row[1]);
        for (int to : aoc::helpers::extract_integers<int>(ss)) {
            graph[from].push_back(to);
            graph[to].push_back(from);
        }
    }
    for (auto& [v, ns] : graph) {
        std::sort(ns.begin(), ns.end());
        ns.erase(std::unique(ns.begin(), ns.end()), ns.end());
    }
    return graph;
}

std::string part1(std::istream& input) {
    return std::to_string(graph_center(build_graph(input)));
}

std::string part2(std::istream& input) {
    using aoc::helpers::Point;
    const Graph g = build_graph(input);
    const int n   = static_cast<int>(g.size());
    const int m   = static_cast<int>(std::lround(std::sqrt(static_cast<double>(n))));
    if (m * m != n)
        throw std::runtime_error("grid is not square");

    int a = -1, b = -1;
    for (const auto& [v, ns] : g) {
        if (ns.size() == 2) {
            a = v;
            break;
        }
    }
    if (a < 0)
        throw std::runtime_error("no corner found");
    const auto da = bfs(g, a);
    for (const auto& [v, ns] : g) {
        if (ns.size() == 2 && v != a && da.at(v) == m - 1) {
            b = v;
            break;
        }
    }
    if (b < 0)
        throw std::runtime_error("no adjacent corner found");
    const auto db = bfs(g, b);

    std::map<int, Point> pos;
    for (const auto& [v, ns] : g) {
        const int x = (da.at(v) - db.at(v) + m - 1) / 2;
        pos.emplace(v, Point{x, da.at(v) - x});
    }

    constexpr Point a1{47, 30}, a2{29, 59}, a3{56, 35};
    const Point p1 = pos.at(1);
    const auto rel = [&](int id) {
        const auto p = pos.at(id);
        return p - p1;
    };

    for (int k = 0; k < 8; ++k) {
        const auto t = [k](Point p) {
            if (k & 1)
                std::swap(p.x, p.y);
            if (k & 2)
                p.x = -p.x;
            if (k & 4)
                p.y = -p.y;
            return p;
        };
        if (t(rel(2)) != a2 - a1)
            continue;
        if (t(rel(3)) != a3 - a1)
            continue;
        const auto [dx, dy] = t(rel(2026));
        return std::to_string(a1.x + dx) + "," + std::to_string(a1.y + dy);
    }
    throw std::runtime_error("no orientation matches the anchors");
}

aoc::Solution solve_day_06(std::istream& input) {
    return aoc::run_parts(input, part1, part2);
}

AOC_REGISTER_DAY(6, solve_day_06)

}  // namespace
