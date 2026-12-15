//
// Created by gabdi on 12/15/2026.
//

#include "WordleDriver.h"


#include <filesystem>
#include <iostream>

#include "Wordle.h"

int main() {
    std::string word = "rebus";
    std::cout << "Word is " <<word << std::endl;
    Wordle wordle("rebus");
    
    std::cout << "Guess is " << "arise" << std::endl;
    std::cout << toShortString(wordle.oneRound("arise")) << std::endl;
    std::cout << std::endl;
    
    std::cout << "Guess is " << "route" << std::endl;
    std::cout << toShortString(wordle.oneRound("route")) << std::endl;
    std::cout << std::endl;
    
    std::cout << "Guess is " << "rules" << std::endl;
    std::cout << toShortString(wordle.oneRound("rules")) << std::endl;
    std::cout << std::endl;
    
    std::cout << "Guess is " << "rebus" << std::endl;
    std::cout << toShortString(wordle.oneRound("rebus")) << std::endl;
    std::cout << std::endl;
}
