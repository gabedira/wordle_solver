//
// Created by gabdi on 12/15/2026.
//

#ifndef WORDLE_SOLVER_WORDLE_H
#define WORDLE_SOLVER_WORDLE_H
#include <string>

#include "Color.h"
#include "Knowledge.h"

class Wordle
{
private:
    std::string word;
    std::vector<size_t> containsCount;


public:
    // Default Constructor
    Wordle(std::string wordIn = "");

    std::vector<Color> oneRound(std::string wordIn) const;

    void set(const std::string &wordIn);

};





#endif //WORDLE_SOLVER_WORDLE_H
