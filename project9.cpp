// File name: project9.cpp
// Author: Gabriel Diraviam
// userid: diraviga
// Email: gabriel.a.diraviam@vanderbilt.edu
// Class: CS2201 @ Vanderbilt U.
// Assignment Number: proj 9
// Description: Tests the Trie Class
// Honor statement: I pledge on my honor that I have neither given nor received any unauthorized
//                  aid.
// Last Changed: 11/20/2019


#include <filesystem>
#include <iostream>
#include "Trie.h"

int main() {
    Trie words;
    std::cout << words.wordCount() << std::endl; // 0
    if (!words.isPrefix(""))
    {
        std::cout << "ERROR, empty string should be prefix in empty trie" << std::endl;
    }

    words.insert("a");

    std::cout << words.wordCount() << std::endl; // 1

    words.insert("at");

    std::cout << words.isWord("a") << " " << words.isWord("b") << std::endl; // T F

    std::cout << words.isPrefix("a") << std::endl; // T

    words.print();
    Trie words2(words);

    words2.print();


    std::cout << words.wordCount() << std::endl; // 20,000

    words.insert("incubate");
    words.insert("premature");

    if (!words.isPrefix("in"))
    {
        std::cout << "ERROR failed to recognize prefix" << std::endl;
    }
    if (!words.isPrefix("pre"))
    {
        std::cout << "ERROR failed to recognize prefix" << std::endl;
    }
    if (words.isPrefix("anti"))
    {
        std::cout << "ERROR incorrectly recognized prefix" << std::endl;
    }

    if (!words.isWord("premature"))
    {
        std::cout << "ERROR, failed to recognize word in TRIE" << std::endl;
    }
    if (!words.isPrefix("premature"))
    {
        std::cout << "ERROR, failed to recognize word in TRIE as a prefix" << std::endl;
    }
    if (words.isWord("in"))
    {
        std::cout << "ERROR, incorrectly recognized word in TRIE" << std::endl;
    }

    words.insert("incubate");
    if (words.wordCount() != 4)
    {
        std::cout << "ERROR adding word already in the TRIE" << std::endl;
    }
    if (!words.isWord("incubate"))
    {
        std::cout << "ERROR adding word already in the TRIE" << std::endl;
    }

    std::cout << "Empty string is prefix: " <<  words.isPrefix("") << std::endl;
    std::cout << "Empty string is word: " << words.isWord("") << std::endl;

    words.insert("incubates");
    if (!words.isWord("incubates") || !words.isWord("incubate"))
    {
        std::cout << "ERROR adding word that is a superset of a word in TRIE" << std::endl;
    }

    std::cout << "Word count: " << words.wordCount() << ". Expected 5" << std::endl;
    std::cout << "The following should be the same: " << std::endl;

    words.print();

    words2 = words;
    words2.print();
    std::cout << std::endl;

    words.loadFromFile("20k.txt");

    std::cout << "Spell Checker" << std::endl;
    std::string in;
    std::cin >> in;
    while (in != "END")
    {
        for (size_t i = 0; i < in.length(); i++)
        {
            if (in[i] >= 'A' && in[i] <= 'Z')
            {
                in[i] = std::tolower(in[i]);
            }
            else if(!('a' <= in[i] && in[i] <= 'z'))
            {
                in.erase(i, 1);
                i--;
            }
        }

        if (!words.isWord(in))
        {
            std::cout << in << ": MISSPELLED" << std::endl;
        }
        else
        {
            std::cout << in << ": CORRECT" << std::endl;
        }
        std::cin >> in;
    }
}