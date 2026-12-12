// File name: TextTwist.h
// Author: Gabriel Diraviam
// userid: diraviga
// Email: gabriel.a.diraviam@vanderbilt.edu
// Class: CS2201 @ Vanderbilt U.
// Assignment Number: proj 10
// Description: headers for the methods in the text twist game
// Honor statement: I pledge on my honor that I have neither given nor received any unauthorized
//                  aid.
// Last Changed:

#ifndef TEXTTWIST_H
#define TEXTTWIST_H

#include "Trie.h"

const int NUM_LETTERS = 7; //we will always be given 7 letters to start with

class TextTwist{
private:
    Trie words;
    Trie validWords;

    //combinations
    //a helper function for process
    //a prefix and a string of remaining letters are passed and valid words are added to the
    //corresponding trie
    //pre: pref and remLetters are strings of < NUM_LETTERS letters.
    //post: if pref is valid, it is added to validWords, function is recursively called
    void combinations(std::string pref, std::string remLetters);

public:
    //Constructor
    //initializes the Trie
    //pre: words Trie is uninitialized
    //post: words trie contains all words from ospd
    TextTwist();

    //process
    //makes each combination of letters and checks if its a valid word
    //adds each valid word to the set
    //pre: str is NUM_LETTERS letters and lowercase, validwords is empty
    //post: validwords now contains valid sub-words of str
    void process(const std::string &str);

    //print
    //prints all the words in the validWords set
    //pre: The validwords trie exists
    //post: The valid words trie is unchanged
    void print();

};

#endif //TEXTTWIST_H
