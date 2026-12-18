
#include <filesystem>
#include <iostream>

#include "Guesser.h"
#include "Knowledge.h"
#include "Trie.h"

int main() {
    
    std::string guess = " ";
    // std::cout << guess1 << std::endl;
    std::string ans;
    std::cout << "Enter a word" << std::endl;
    std::cin >> ans;
    Wordle wordle(ans);

    size_t correctLength = ans.length();
    Guesser guesser("words_alpha.txt", correctLength);

    size_t numRounds = 0;
    std::string feedback;
    bool debug = true;

    while (guess != ans) {
        numRounds++;
        std::cout << "Round " << numRounds << ": " << std::endl;
        std::string input;

        if (!debug) {
            try {
                guess = guesser.nextGuess(true);
                std::cout << guess << std::endl;
            } catch (const std::exception& e) {
                std::cout << "empty dictionary" << std::endl;
                break;
            }
        } else {
            std::cin >> input;
            if (input.length() != correctLength) {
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
        }


        // std::cout << guess << std::endl;
        feedback = toShortString(wordle.oneRound(guess));
        std::cout << feedback << std::endl;
        guesser.updateKnowledge(guess, feedback, true);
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
