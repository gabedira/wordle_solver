// File name: Trie.cpp
// Author: Gabriel Diraviam
// userid: diraviga
// Email: gabriel.a.diraviam@vanderbilt.edu
// Class: CS2201 @ Vanderbilt U.
// Assignment Number: proj 9
// Description: Method definitions for the Trie class
// Honor statement: I pledge on my honor that I have neither given nor received any unauthorized
//                  aid.
// Last Changed: 11/20/2019

#include "Trie.h"
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <stack>

// Default Constructor
Trie::Trie(): myRoot(new TrieNode(' ', false))
{}


// Copy Constructor
// pre:  Class object, rhs, exists
// post: Object is initialized to be a copy of the parameter
Trie::Trie(const Trie& rhs): myRoot(nullptr)
{
    if(rhs.myRoot != nullptr)
    {
        myRoot = new TrieNode(*(rhs.myRoot));
    }
}

// Class Destructor
// Destroys a Trie
// pre:  Class object exists
// post: Class object does not exist
Trie::~Trie()
{
    delete myRoot;
    myRoot = nullptr;
}

// Assignment operator
// Assigns a Trie to another
// pre: both class objects exist
// post: this class object gets assigned a copy of the parameter class object
const Trie& Trie::operator= (const Trie& rhs)
{
    if (this != &rhs)
    {
        Trie temp(rhs);
        std::swap(myRoot, temp.myRoot);
    }
    return *this;
}

// Insert
// Inserts str into the Trie.
// pre: trie exists, word is all lowercase
// post: word is inserted into trie
void Trie::insert(const std::string& word)
{
    myRoot->insert(word);
}

// delete
// deletes str from the Trie.
// pre: trie exists, word is all lowercase
// post: word is deleted from trie
// ret: 2 - was not a word to begin with, nothing changed
//      1 - was a word to begin with, deleted successfully
//      0 - was a word to begin with, pruned branch
//      -1 - something went wrong
// TODO: complete this
// int Trie::delete_word(const std::string& word)
// {
//     if (!this->isWord(word)) {
//         return 2;
//     }
//
//     TrieNode* current = myRoot;
//
//     std::string temp_word = word;
//     TrieNode** pointers = new TrieNode*[temp_word.length()];
//
//     int i = 0;
//     while (temp_word.length() > 1) {
//         current = current->children[temp_word[0] - 'a'];
//         pointers[i] = current;
//         temp_word = temp_word.substr(1);
//         i++;
//     }
//     current = current->children[temp_word[0] - 'a'];
//     pointers[i] = current;
//
//     current->contains = false;
//     if (current->isPrefix("")) {
//         return 1;
//     }
//     current = myRoot;
//     for (int j = word.length() - 1; j >= 0; j--) {
//         if (current->contains) {}
//     }
//     return 3;
// }


// loadFromFile
// inserts all words from the specified file into the Trie. Throws std::invalid_argument
// exception if the file cannot be opened.
// pre: trie exists
// post: trie now includes all words from the file
void Trie::loadFromFile(const std::string& fileName)
{
    std::string str;
    std::ifstream file(fileName.c_str());
    // Do error checking here
    if (!file) {
        throw std::invalid_argument("Unable to open file");
    }

    while (file >> str)
    {
        this->insert(str);
    }

    file.close();

}

// isWord
// checks if word is in the Trie
// pre: word is all lowercase
// post: trie is unchanged
bool Trie::isWord(const std::string& word) const
{
    return myRoot->isWord(word);
}

// isPrefix
// checks if pre is a prefix of a word in the Trie
// pre: pre is all lowercase
// post: trie is unchanged
bool Trie::isPrefix(const std::string& pre) const
{
    return myRoot->isPrefix(pre);
}

// print
// prints all words in the Trie in alphabetical order
// pre: trie exits
// post: trie is unchanged
void Trie::print() const
{
    myRoot->print("");
}


// count
// returns a count of all the words in the Trie
// pre: trie exists
// post: trie is unchanged
size_t Trie::wordCount() const
{
    return myRoot->wordCount();
}

void Trie::subTrie(const Knowledge knowledge) {
    size_t wordLength = knowledge.getWordLength();

    if (wordLength == 0) {
        std::cout << "Error: give a nonempty knowledge" << std::endl;
        return;
    }

    // if (wordLength == 1) {
    //     for (size_t i = 0; i < NUM_CHARS; i++) {
    //         delete myRoot->children[i];
    //         myRoot->children[i] = nullptr;
    //     }
    //     return;
    // }

    auto validNext = knowledge.getBoolPossibleAt(0);
    for (size_t i = 0; i< NUM_CHARS; i++) {
        if (validNext[i]) {
            if (myRoot->children[i] != nullptr) {
                myRoot->children[i]->subTrie(knowledge);
            }

        }else {
            delete myRoot->children[i];
            myRoot->children[i] = nullptr;
        }
    }

    tidy();
}

void Trie::shave(size_t level) {
    myRoot->shave(level+1);
    tidy();
}

void Trie::tidy() {
    myRoot->tidy(nullptr);
}

size_t Trie::leafCount() const {
    return myRoot->leafCount();
}

std::list<std::string> Trie::getList() {
    std::list<std::string>* myList = new std::list<std::string>;
    myRoot->addToList("", myList);
    return *myList;
}