#pragma once

namespace aoc::helpers {

struct Point {
    int x{};
    int y{};

    friend constexpr Point operator+(Point left, Point right) { return {left.x + right.x, left.y + right.y}; }
    friend constexpr Point operator-(Point left, Point right) { return {left.x - right.x, left.y - right.y}; }
    friend constexpr Point operator/(Point left, int right) { return {left.x / right, left.y / right}; }
    friend constexpr Point operator*(Point left, int right) { return {left.x * right, left.y * right}; }

    friend constexpr bool operator==(Point, Point) = default;
};

}  // namespace aoc::helpers
