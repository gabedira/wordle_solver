//
// Created by gabdi on 12/15/2026.
//

#ifndef WORDLE_SOLVER_COLOR_H
#define WORDLE_SOLVER_COLOR_H
#include <string>
#include <vector>

enum class Color {
    Grey,    // 0
    Yellow,  // 1
    Green    // 2
};

inline std::string toString(Color color) {
    switch (color) {
        case Color::Grey: return "Grey";
        case Color::Yellow:  return "Yellow";
        case Color::Green:  return "Green";
    }
    return "Unknown"; // Handles invalid integer casts
}

inline std::string toString(std::vector<Color> colors) {
    std::string ret = "";
    for (size_t i = 0; i < colors.size(); i++) {
        ret += toString(colors[i]) + " ";
    }
    return ret;
}

inline std::string toShortString(Color color) {
    switch (color) {
        case Color::Grey: return "R";
        case Color::Yellow:  return "Y";
        case Color::Green:  return "G";
    }
    return "Unknown"; // Handles invalid integer casts
}

inline std::string toShortString(std::vector<Color> colors) {
    std::string ret = "";
    for (size_t i = 0; i < colors.size(); i++) {
        ret += toShortString(colors[i]);
    }
    return ret;
}


#endif //WORDLE_SOLVER_COLOR_H
