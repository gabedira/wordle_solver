//
// Created by gabdi on 12/15/2026.
//

#include "Wordle.h"

#include <algorithm>
#include <iostream>

Wordle::Wordle(std::string wordIn):word(wordIn), containsCount(NUM_LETTERS, 0) {
    for (size_t i = 0; i < word.length(); i++) {
        containsCount[word[i] - 'a']++;
    }
}

std::vector<Color> Wordle::oneRound(std::string wordIn) {
    if (wordIn.length() != word.length()) {
        std::cout << "Error: Inputted word has incorrect length" << std::endl;
    }

    std::vector<Color> ret(wordIn.length(), Color::Grey);

    for (char letter = 'a'; letter <= 'z'; letter++) {
        if (!wordIn.contains(letter)) {
            continue;
        }

//        size_t countIn = std::ranges::count(wordIn, letter);
        size_t numNotGrey = 0;
        for (size_t pos = 0; pos < wordIn.length(); pos++) {
            if (wordIn[pos] == letter && word[pos] == letter) {
                ret[pos] = Color::Green;
                numNotGrey++;
            }
        }

        size_t pos = 0;
        while (numNotGrey < containsCount[letter - 'a'] && pos < wordIn.length()) {
            if (wordIn[pos] == letter && word[pos] != letter) {
                ret[pos] = Color::Yellow;
                numNotGrey++;
            }
            pos++;
        }

    }

    return ret;

}

