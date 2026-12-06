#include <istream>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <queue>

#include "aoc/registry.hpp"
#include "aoc/solution.hpp"
#include "helpers/input.h"
#include "helpers/parse.h"

namespace {

class Button {
public:
    Button(uint8_t v) : val(v) {}
    virtual void press() = 0;
    virtual uint64_t pressFor(uint64_t v) = 0;
    static void reset() { value = 0; }
    static uint64_t get_value() { return value; }
protected:
    inline static uint64_t value = 0;
    uint8_t val;
};

class AddButton final: public Button { 
public:
    AddButton(uint8_t v) : Button(v) {}
    void press() override { 
        value = value * 10 + val;
    }
    uint64_t pressFor(uint64_t v) override {
        uint64_t result = v * 10 + val;
        return result < 10000 ? result : v;
    }
};

class MultButton final: public Button {
public:
    MultButton(uint8_t v) : Button(v) {}
    void press() override {
        value *= val;
    }
    uint64_t pressFor(uint64_t v) override {
        uint64_t result = v * val;
        return result < 10000 ? result : v;
    }
};

class DivButton: public Button {
public:
    DivButton(uint8_t v) : Button(v) {}
    void press() override { 
        value /= val;
    }
    uint64_t pressFor(uint64_t v) override {
        uint64_t result = v / val;
        return result < 10000 ? result : v;
    }
};

class ChangeButton final: public Button {
public:
    ChangeButton(uint8_t v, uint8_t t) : Button(v), to(t) {}
    void press() override { 
        std::string str = std::to_string(value);
        std::replace(str.begin(), str.end(), '0' + val, '0' + to);
        value = std::stoi(str);
    }
    uint64_t pressFor(uint64_t v) override {
        std::string str = std::to_string(v);
        std::replace(str.begin(), str.end(), '0' + val, '0' + to);
        uint64_t result = std::stoi(str);
        return result < 10000 ? result : v;
    }
private:
    uint8_t to;
};

class OctButton final: public Button {
public:
    OctButton() : Button(0) {}
    void press() override {
        uint64_t result     = 0;
        uint64_t multiplier = 1;
        uint64_t temp       = value;

        while (temp > 0) {
            result += (temp % 8) * multiplier;
            temp /= 8;
            multiplier *= 10;
        }

        value = result;
    }
    uint64_t pressFor(uint64_t v) {
        uint64_t result     = 0;
        uint64_t multiplier = 1;
        uint64_t temp       = v;
        while (temp > 0) {
            result += (temp % 8) * multiplier;
            temp /= 8;
            multiplier *= 10;
        }
        return result < 10000 ? result : v;
    }
};

class BkspButton final: public DivButton {
public:
    BkspButton() : DivButton(10) {}
};

static std::unique_ptr<Button> create_button(std::string_view str) {
    if (str.size() < 3 || str.front() != '[' || str.back() != ']') 
        throw std::invalid_argument("Invalid button format: " + std::string(str));

    // [A]
    if (str.size() == 3 && std::isdigit(str[1])) 
        return std::make_unique<AddButton>(str[1] - '0');

    // [*A] [/A]
    if (str.size() == 4 && std::isdigit(str[2])) {
        uint8_t digit = str[2] - '0';
        if (str[1] == '*') 
            return std::make_unique<MultButton>(digit);
        if (str[1] == '/') 
            return std::make_unique<DivButton>(digit);
    }

    // [oct]
    if (str == "[oct]") 
        return std::make_unique<OctButton>();

    // [bksp]
    if (str == "[bksp]") 
        return std::make_unique<BkspButton>();

    // [A->B]
    if (str.size() == 6 && str[2] == '-' && str[3] == '>' && std::isdigit(str[1]) && std::isdigit(str[4])) 
        return std::make_unique<ChangeButton>(str[1] - '0', str[4] - '0');

    throw std::invalid_argument("Unknown button: " + std::string(str));
}

std::vector<std::vector<int>> generate_sequences(int n, int max_len = 3) {
    std::vector<std::vector<int>> result;
    std::vector<int> current;

    auto backtrack = [&](auto& self) -> void {
        if (!current.empty()) {
            result.push_back(current);
        }
        if (static_cast<int>(current.size()) == max_len) {
            return;
        }
        for (int i = 1; i <= n; ++i) {
            current.push_back(i);
            self(self);
            current.pop_back();
        }
    };

    backtrack(backtrack);
    return result;
}

std::string part1(std::istream& input) {
    Button::reset();
    const auto in = aoc::helpers::parse_grid<std::string>(input, ' ');
    std::vector<std::unique_ptr<Button>> buttons;
    for (const auto& b : in[0])
        buttons.emplace_back(create_button(b));
    std::unordered_set<uint64_t> unique_values;
    for (const auto& seq : generate_sequences(static_cast<int>(buttons.size()))) {
        Button::reset();
        for (int idx : seq) {
            buttons[idx - 1]->press();
        }
        unique_values.insert(Button::get_value());
    }

    uint64_t ans = 0;
    for (const auto& val : unique_values)
        ans += val;

    return std::to_string(ans);
}

std::string part2(std::istream& input) {
    Button::reset();
    const auto in = aoc::helpers::parse_grid<std::string>(input, ' ');
    std::vector<std::unique_ptr<Button>> buttons;
    for (const auto& b : in[0])
        buttons.emplace_back(create_button(b));
    std::unordered_set<uint64_t> unique_values;
    std::queue<uint64_t> q;
    q.push(Button::get_value());
    while (!q.empty()) {
        auto v = q.front();
        q.pop();
        for (const auto& b : buttons) {
            uint64_t new_v = b->pressFor(v);
            if (unique_values.insert(new_v).second)
                q.push(new_v);
        }
    }

    uint64_t ans = 0;
    for (const auto& val : unique_values)
        ans += val;

    return std::to_string(ans);
}

aoc::Solution solve_day_05(std::istream& input) {
    return aoc::run_parts(input, part1, part2);
}

AOC_REGISTER_DAY(5, solve_day_05)

}  // namespace
