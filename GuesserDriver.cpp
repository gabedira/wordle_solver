
#include <filesystem>
#include <iostream>

#include "Guesser.h"
#include "Knowledge.h"
#include "Trie.h"

int main() {

    Guesser guesser("ospd.txt", 5);
    std::string guess = " ";
    // std::cout << guess1 << std::endl;
    std::string ans;
    std::cout << "Enter a word" << std::endl;
    std::cin >> ans;
    Wordle wordle(ans);
    size_t numRounds = 0;
    std::string feedback;

    while (guess != ans) {
        numRounds++;
        std::cout << "Round " << numRounds << ": " << std::endl;
        std::string input;
        std::cin >> input;
        if (input.length() != 5) {
            try {
                guess = guesser.nextGuess(true);
                std::cout << guess << std::endl;
            } catch (const std::exception& e) {
                std::cout << "empty dictionary" << std::endl;
                break;
            }

        }else {
            guess = input;
        }


        // std::cout << guess << std::endl;
        feedback = toShortString(wordle.oneRound(guess));
        std::cout << feedback << std::endl;
        guesser.updateKnowledge(guess, feedback);
        // guesser.printKnowledge();
        std::cout << std::endl;

        if (numRounds > 100)
            return -1;
    }

    if (numRounds <= 6) {
        std::cout << "Guesser won!" << std::endl;
    }
    else {
        std::cout << "Guesser lost." << std::endl;
    }
}
