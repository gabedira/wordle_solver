//
// Created by gabdi on 12/15/2026.
//

#ifndef WORDLE_SOLVER_GUESSER_H
#define WORDLE_SOLVER_GUESSER_H
#include "Knowledge.h"
#include "Trie.h"
#include "Wordle.h"


class Guesser {
private:
    Trie possibleWords;
    Knowledge knowledge;
    size_t wordLength;
    Wordle helperWordle;
    std::list<std::string> firstGuessList = {"eau", "spae", "raise", "ranids", "gilders", "cardings",
        "ostracine", "logarithms"};
    bool isFirstGuess;
    std::string firstGuess(bool verbose);

public:
    Guesser(std::string fileName, size_t inWordLength);

    std::string nextGuess(bool verbose);

    void updateKnowledge(std::string guess, std::string feedback, bool verbose = false);

    void printKnowledge() const;

    // std::string getColorfulString(std::string guess, std::string feedback) const;
};


#endif //WORDLE_SOLVER_GUESSER_H
