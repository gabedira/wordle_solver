// File name: Trie.h
// Author: Gabriel Diraviam
// userid: diraviga
// Email: gabriel.a.diraviam@vanderbilt.edu
// Class: CS2201 @ Vanderbilt U.
// Assignment Number: proj 9
// Description: Headers for the functions in the Trie class
// Honor statement: I pledge on my honor that I have neither given nor received any unauthorized
//                  aid.
// Last Changed: 11/20/2019


#ifndef TRIE_H
#define TRIE_H

#include <cstddef>
#include "TrieNode.h"
#include "Knowledge.h"

class Trie
{
private:

    TrieNode *myRoot;

public:
    // Default Constructor
    Trie();

    // Copy Constructor
    // pre:  Class object, rhs, exists
    // post: Object is initialized to be a copy of the parameter
    Trie(const Trie& rhs);

    // Class Destructor
    // Destroys a Trie
    // pre:  Class object exists
    // post: Class object does not exist
    ~Trie();

    // Assignment operator
    // Assigns a Trie to another
    // pre: both class objects exist
    // post: this class object gets assigned a copy of the parameter class object
    const Trie& operator= (const Trie& rhs);

    // Insert
    // Inserts str into the Trie.
    // pre: trie exists, word is all lowercase
    // post: word is inserted into trie
    void insert(const std::string& word);

    // Delete
    // Deletes str from the Trie, and prunes the trie if necessary.
    // pre: trie exists, word is all lowercase
    // post: word is inserted into trie
    int delete_word(const std::string& word);

    // loadFromFile
    // inserts all words from the specified file into the Trie. Throws std::invalid_argument
    // exception if the file cannot be opened.
    // pre: trie exists
    // post: trie now includes all words from the file
    void loadFromFile(const std::string& fileName);

    // isWord
    // checks if word is in the Trie
    // pre: word is all lowercase
    // post: trie is unchanged
    bool isWord(const std::string& word) const;

    // isPrefix
    // checks if pre is a prefix of a word in the Trie
    // pre: pre is all lowercase
    // post: trie is unchanged
    bool isPrefix(const std::string& pre) const;

    // print
    // prints all words in the Trie in alphabetical order
    // pre: trie exits
    // post: trie is unchanged
    void print() const;

    // count
    // returns a count of all the words in the Trie
    // pre: trie exists
    // post: trie is unchanged
    size_t wordCount() const;

    size_t wordCount(Knowledge knowledge) const;

    void subTrie(const Knowledge knowledge);

    void shave(size_t level);

    void tidy();

    size_t leafCount() const;

    std::list<std::string> getList();
};

#endif //TRIE_H
