//
// Created by gabdi on 12/12/2026.
//

#ifndef WORDLE_SOLVER_KNOWLEDGE_H
#define WORDLE_SOLVER_KNOWLEDGE_H

const int WORD_LENGTH = 5;
const int NUM_LETTERS = 26;

#include <string>
#include <list>
#include <vector>

// #include "TrieNode.h"
enum class Color {
    Grey,    // 0
    Yellow,  // 1
    Green    // 2
};

class Knowledge
{
private:
    size_t wordLength;
    std::vector<std::vector<bool>> possibleLetters;
    std::vector<bool> mustContain;

    // Copy Constructor
    // pre:  Class object, rhs, exists
    // post: Object is initialized to be a copy of the parameter
    Knowledge(const std::vector<std::vector<bool>> rhsPossibleLetters);


public:
    // Default Constructor
    Knowledge(size_t length);

    // Copy Constructor
    // pre:  Class object, rhs, exists
    // post: Object is initialized to be a copy of the parameter
    Knowledge(const Knowledge& rhs);



    // Class Destructor
    // Destroys a Knowledge object
    // pre:  Class object exists
    // post: Class object does not exist
    // ~Knowledge();

    // Assignment operator
    // Assigns a Knowledge object to another
    // pre: both class objects exist
    // post: this class object gets assigned a copy of the parameter class object
    const Knowledge& operator= (const Knowledge& rhs);

    // Update
    // Updates the Knowledge object with knowledge obtained from the new word.
    void update(const std::string& word, std::vector<Color> feedback);

    void update(const std::string& word, std::string feedback);

    // gives the subknowledge starting at position start
    Knowledge subKnowledge(size_t start) const;

    std::vector<char> possibleAt(size_t index) const;

    std::vector<bool> boolPossibleAt(size_t index) const;

    size_t numPossibleAt(size_t index) const;

    void print() const;

    size_t getWordLength() const;


};




#endif //WORDLE_SOLVER_KNOWLEDGE_H
