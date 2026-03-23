// dice_util.hpp
#pragma once

struct Dice {
    int base, dice, sides;

    Dice(int b = 0, int d = 0, int s = 0) : base(b), dice(d), sides(s) {}

    static Dice parse(const std::string& s) {
        int base = 0, dice = 0, sides = 0;
        sscanf(s.c_str(), "%d+%dd%d", &base, &dice, &sides);
        return Dice(base, dice, sides);
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << base << "+" << dice << "d" << sides;
        return oss.str();
    }

    int roll() const {
        int result = base;
        for (int i = 0; i < dice; ++i)
            result += 1 + (rand() % sides);
        return result;
    }
};
