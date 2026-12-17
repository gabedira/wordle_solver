//
// Created by gabdi on 12/12/2026.
//

#include "Knowledge.h"

#include <format>
#include <stdexcept>
#include <iostream>
#include <fstream>
#include "Color.h"
#include <vector>
#include <list>

// Default Constructor
Knowledge::Knowledge(size_t length) :wordLength(length), possibleLetters(wordLength,
    std::vector<bool>(NUM_CHARS, true)),
    mustContain(NUM_CHARS, false){
}

// Copy Constructor
// pre:  Class object, rhs, exists
// post: Object is initialized to be a copy of the parameter
Knowledge::Knowledge(const Knowledge& rhs): wordLength(rhs.wordLength), possibleLetters(rhs.possibleLetters),
    mustContain(rhs.mustContain) {
}

// Assignment operator
// Assigns a Trie to another
// pre: both class objects exist
// post: this class object gets assigned a copy of the parameter class object
const Knowledge& Knowledge::operator= (const Knowledge& rhs) {
    if (this != &rhs)
    {
        Knowledge temp(rhs);
        std::swap(wordLength, temp.wordLength);
        std::swap(possibleLetters, temp.possibleLetters);
        std::swap(mustContain, temp.mustContain);
    }
    return *this;
}

void Knowledge::update(const std::string& word, std::string feedback) {
    std::vector<Color> colors(wordLength);
    for (size_t i = 0; i < feedback.length(); i++) {
        if (feedback[i] == 'G') {
            colors[i] = Color::Green;
        }else if (feedback[i] == 'R') {
            colors[i] = Color::Grey;
        }else {
            colors[i] = Color::Yellow;
        }

    }

    update(word, colors);
}


// Insert
// Inserts str into the Trie.
// feedback: 0 - grey
//           1 - yellow
//           2 - green
void Knowledge::update(const std::string& word, std::vector<Color> feedback) {
    for (char letter = 'a'; letter <= 'z'; letter++) {
        int count = std::count(word.begin(), word.end(), letter);
        if (count == 0) {
            continue;
        }else if (count == 1) {
            auto pos = word.find(letter);
            if (pos == std::string::npos) {
                std::cout << "Error we should not be here" << std::endl;
                return;
            }

            if (feedback[pos] == Color::Grey) // grey
            {
                for (size_t j = 0; j < wordLength ; j++) {
                    possibleLetters[j][letter - 'a'] = false;
                }


            }
            else if (feedback[pos] == Color::Yellow) // yellow
            {
                possibleLetters[pos][letter - 'a'] = false;
                mustContain[letter - 'a'] = true;
            }
            else // green
            {
                for (int j = 0; j < NUM_CHARS; j++) {
                    if (j != letter - 'a')
                    {possibleLetters[pos][j] = false;}
                }
                mustContain[letter - 'a'] = false;
            }


        }
        else { // count > 1
            std::list<size_t> poses = {};
            for (size_t i = 0; i < word.size(); i++) {
                if (word[i] == letter) {
                    poses.push_back(i);
                }
            }

            bool someGrey = false;
            bool someYellow = false;
            bool someGreen = false;
            for (auto spot: poses) {
                if (feedback[spot] == Color::Grey) {
                    someGrey = true;
                } else if (feedback[spot] == Color::Yellow) {
                    someYellow = true;
                }else {
                    someGreen = true;
                }
            }

            if (someYellow) {
                mustContain[letter - 'a'] = true;
            }else {
                mustContain[letter - 'a'] = false;
            }

            if (someGrey && !someYellow && !someGreen) {
                for (size_t pos = 0; pos < wordLength; pos ++) {
                    possibleLetters[pos][letter - 'a'] = false;
                }
            }
            else if(someGrey && !someYellow && someGreen) {
                for (size_t pos = 0; pos < wordLength; pos ++) {
                    possibleLetters[pos][letter - 'a'] = false;
                }
                for (auto pos: poses) {
                    if (feedback[pos] == Color::Green) {
                        possibleLetters[pos][letter - 'a'] = true;

                        for (int j = 0; j < NUM_CHARS; j++ ) {
                            if(j + 'a' != letter) {
                                possibleLetters[pos][j] = false;
                            }
                        }
                    }
                }
            }
            else if(someGrey && someYellow && !someGreen) {
                for (size_t pos = 0; pos < wordLength; pos++) {
                    if (word[pos] == letter && (feedback[pos] == Color::Yellow || feedback[pos] == Color::Grey)) {
                        possibleLetters[pos][letter - 'a'] = false;
                    }
                }
            }
            else if(!someGrey && !someYellow && someGreen) {
                for (size_t pos = 0; pos < wordLength; pos++) {
                    if (word[pos] == letter) {
                        for (int i = 0; i < NUM_CHARS; i++) {
                            if (i + 'a' != letter) {
                                possibleLetters[pos][i] = false;
                            }
                        }
                    }
                }
            }
            else if(!someGrey && someYellow && !someGreen) {
                for (size_t pos = 0; pos < wordLength; pos++) {
                    if (word[pos] == letter) {
                        possibleLetters[pos][letter - 'a'] = false;
                    }
                }
            }
            else if(!someGrey && someYellow && someGreen) {
                for (size_t pos = 0; pos < wordLength; pos++) {
                    if (word[pos] == letter) {
                        if (feedback[pos] == Color::Yellow) {
                            possibleLetters[pos][letter - 'a'] = false;
                        }
                        else { // Green
                            for (int i = 0; i < NUM_CHARS; i++) {
                                if (i + 'a' != letter) {
                                    possibleLetters[pos][i] = false;
                                }
                            }
                        }
                    }
                }
            }
            else if(someGrey && someYellow && someGreen) {
                for (size_t pos = 0; pos < wordLength; pos++) {
                    if (word[pos] == letter) {
                        if (feedback[pos] == Color::Yellow || feedback[pos] == Color::Grey) {
                            possibleLetters[pos][letter - 'a'] = false;
                        }
                        else { // Green
                            for (int i = 0; i < NUM_CHARS; i++) {
                                if (i + 'a' != letter) {
                                    possibleLetters[pos][i] = false;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void Knowledge::print() const {
    for (size_t i = 0; i < wordLength; i++) {
        std::cout << i+1 << ": ";
        for (char c : possibleAt(i)) {
            std::cout << c << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "Must contain: ";
    for (char i = 'a'; i <= 'z'; i++) {
        if (mustContain[i - 'a']) {
            std::cout << i << " ";
        }
    }
    std::cout << std::endl;

}


std::vector<char> Knowledge::possibleAt(size_t index) const {
    std::vector<char> ret;
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if (possibleLetters[index][i]) {
            ret.push_back(i + 'a');
        }
    }
    return ret;
}

std::vector<char> Knowledge::getMustContains() const {
    std::vector<char> ret;
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if (mustContain[i]) {
            ret.push_back(i + 'a');
        }
    }
    return ret;
}

size_t Knowledge::numPossibleAt(size_t index) const {
    size_t count = 0;
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if (possibleLetters[index][i]) {
            count ++;
        }
    }
    return count;
}

// NOTE: Information is lost here, may need to update
Knowledge Knowledge::subKnowledge(size_t start) const {
    std::vector<std::vector<bool>> sub (possibleLetters.begin()+ start, possibleLetters.end());

    Knowledge ret(sub);
    return ret;
}

// Can pass junk for omittedLetter to not omit anything
Knowledge Knowledge::subKnowledge(size_t start, char omittedLetter) const {
    std::vector<std::vector<bool>> sub (possibleLetters.begin()+ start, possibleLetters.end());
    std::vector<bool> subMustContain(mustContain);
    if ('a' <= omittedLetter && omittedLetter <= 'z') {
        subMustContain[omittedLetter - 'a'] = false;
    }


    Knowledge ret(sub, subMustContain);
    return ret;
}

// Copy Constructor
// pre:  Class object, rhs, exists
// post: Object is initialized to be a copy of the parameter
Knowledge::Knowledge(const std::vector<std::vector<bool>> rhsPossibleLetters):wordLength(rhsPossibleLetters.size()),
possibleLetters(rhsPossibleLetters), mustContain(NUM_CHARS, false) {
}

Knowledge::Knowledge(const std::vector<std::vector<bool>> rhsPossibleLetters, std::vector<bool> rhsMustContain):
wordLength(rhsPossibleLetters.size()),possibleLetters(rhsPossibleLetters), mustContain(rhsMustContain) {
}

size_t Knowledge::getWordLength() const{
    return wordLength;
}

std::vector<bool> Knowledge::getBoolPossibleAt(size_t index) const {
    return possibleLetters[index];
}

std::vector<bool> Knowledge::getBoolMustContains() const {
    return mustContain;
}
