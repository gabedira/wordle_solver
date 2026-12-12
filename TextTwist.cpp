// File name: TextTwist.cpp
// Author: Gabriel Diraviam
// userid: diraviga
// Email: gabriel.a.diraviam@vanderbilt.edu
// Class: CS2201 @ Vanderbilt U.
// Assignment Number: proj 10
// Description: method definitions for the text twist game
// Honor statement: I pledge on my honor that I have neither given nor received any unauthorized
//                  aid.
// Last Changed:

#include "TextTwist.h"

//combinations
//a helper function for process
//a prefix and a string of remaining letters are passed and valid words are added to the
//corresponding trie
//pre: pref and remLetters are strings of < NUM_LETTERS letters.
//post: if pref is valid, it is added to validWords, function is recursively called
void TextTwist::combinations(std::string pref, std::string remLetters)
{
    if (validWords.isWord(pref)) //if a nonempty string is already a valid word
                                                  // then we do not need to explore it again
    {
        return;
    }

    if (!words.isPrefix(pref)) //if a string is not a prefix then we do not want to continue
                               // exploring it
    {
        return;
    }

    if (pref.length() >= 3 && words.isWord(pref)) //we add valid words of more than 3 letters
    {
        validWords.insert(pref);
    }

    std::string temp1 = pref;
    std::string temp2 = remLetters;

    for (size_t i = 0; i < remLetters.length(); i++) //we take the string and push each of the
            // letters in remaining letters onto it and then check all subsequent combinations
    {
        pref.push_back(remLetters[i]);
        remLetters.erase(remLetters.begin() + i);
        combinations(pref, remLetters);
        pref = temp1;
        remLetters = temp2;
    }
}

//Constructor
//initializes the Trie
//pre: words Trie is uninitialized
//post: words trie contains all words from ospd
TextTwist::TextTwist(): words(), validWords()
{
    words.loadFromFile("ospd.txt");
}

//process
//makes each combination of letters and checks if its a valid word
//adds each valid word to the set
//pre: str is NUM_LETTERS letters and lowercase, validwords is empty
//post: validwords now contains valid sub-words of str
void TextTwist::process(const std::string &str)
{
    combinations("", str);
}

//print
//prints all the words in the validWords set
//pre: The validwords trie exists
//post: The validwords trie is unchanged
void TextTwist::print()
{
    validWords.print();
}

