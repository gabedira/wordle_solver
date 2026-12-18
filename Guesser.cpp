//
// Created by gabdi on 12/15/2026.
//

#include "Guesser.h"

#include <iostream>
#include <random>

Guesser::Guesser(std::string fileName, size_t inWordLength) : knowledge(inWordLength), isFirstGuess(true) {
    possibleWords.loadFromFile(fileName);
    possibleWords.shave(inWordLength);
}

std::string Guesser::firstGuess(bool verbose = false) {
    std::string ret;
    for (std::string w : firstGuessList) {
        if (w.length() == knowledge.getWordLength()) {
            if (verbose) {
                std::cout << "Using default first guess" << std::endl;
            }
            ret = w;
            break;
        }
    }
    isFirstGuess = false;
    return ret;
}

std::string Guesser::nextGuess(bool verbose = false) {
    std::string bestWord;
    if (isFirstGuess) {
        bestWord = firstGuess(verbose);
    }

    if (!bestWord.empty()) {
        return bestWord;
    }


    if (possibleWords.wordCount() == 0) {
        throw std::invalid_argument("Dictionary is empty");
    }

    std::list<std::string> wordList = possibleWords.getList();
    bestWord = wordList.front();
    size_t bestTotal = wordList.size()*wordList.size()+1;
    size_t numTested = 0;

    std::list<std::string> subWordList;

    if (wordList.size() > 100) {
        std::mt19937 gen{std::random_device{}()};
        std::sample(wordList.begin(), wordList.end(), std::back_inserter(subWordList), 100, gen);

    }else {
        subWordList = wordList;
    }

    for (const std::string& word1 : subWordList) {
        size_t total = 0;
        numTested++;
        if (verbose && numTested % 10 == 0){
            std::cout << "Tested "  << numTested <<  " out of " << subWordList.size() << std::endl;
        }
        if (verbose && numTested == subWordList.size()) {
            std::cout << std::endl;
        }


        for (const std::string& word2 : subWordList) {
            // std::cout << "Testing " << word1 << " and " << word2 << std::endl;

            helperWordle.set(word2);
            Knowledge know2 = knowledge;
            know2.update(word1, helperWordle.oneRound(word1));
            Trie trie2 = possibleWords;
            trie2.subTrie(know2);
            total += trie2.wordCount();
        }

        if (total < bestTotal) {
            bestTotal = total;
            bestWord = word1;
        }
    }
    return bestWord;
}

void Guesser::updateKnowledge(std::string guess, std::string feedback, const bool verbose) {
    knowledge.update(guess, feedback);
    possibleWords.subTrie(knowledge);
    if (verbose) {
        printKnowledge();
        std::cout << possibleWords.wordCount() << " possible words" << std::endl;
    }

    // if (possibleWords.wordCount() < 100) {
    //     possibleWords.print();
    // }
}



void Guesser::printKnowledge() const {
    knowledge.print();
}