// File name: TrieNode.cpp
// Author: Gabriel Diraviam
// userid: diraviga
// Email: gabriel.a.diraviam@vanderbilt.edu
// Class: CS2201 @ Vanderbilt U.
// Assignment Number: proj 9
// Description: Headers for the functions in the TrieNode class
// Honor statement: I pledge on my honor that I have neither given nor received any unauthorized
//                  aid.
// Last Changed: 11/20/2019

#ifndef TRIENODE_H
#define TRIENODE_H
#include <cstddef>   // make gcc & CLion happy
#include <list>
#include <string>

#include "Knowledge.h"
// const int NUM_CHARS = 26;

class TrieNode
{
private:

    typedef TrieNode* TrieNodePtr;
    char val;
    bool contains;
    TrieNodePtr children[NUM_CHARS];
    //TrieNodePtr parent;

public:
    // Class Constructor
    // TrieNode(char c, bool b, TrieNode* parent);
    TrieNode(char c, bool b);

    // Copy Constructor
    // pre:  Class object, rhs, exists
    // post: Object is initialized to be a copy of the parameter
    TrieNode(const TrieNode& rhs);

    // Class Destructor
    // Destroys a TrieNode
    // pre:  Class object exists
    // post: Class object does not exist
    ~TrieNode();

    // Assignment operator
    // Assigns a TrieNode to another
    // pre: both class objects exist
    // post: this class object gets assigned a copy of the parameter class object
    const TrieNode& operator= (const TrieNode& rhs);

    // Insert
    // Inserts str starting with the given TrieNode. Creates new ones as needed, and sets the flag
    // on the last node
    // pre: node exists
    // post str is inserted
    void insert(const std::string& str);

    // Delete
    // Deletes str starting with the given TrieNode. Creates new ones as needed, and sets the flag
    // on the last node
    // pre: node exists
    // post str is inserted
    int delete_word(const std::string& str);

    // isWord
    // checks if str is in the sub-Trie starting at the given node. Otherwise returns false
    // pre: node exists, str is all lowercase
    // post: node is unchanged
    bool isWord(const std::string& str) const;

    // isPrefix
    // checks if pre is a prefix of a word in the sub-Trie starting at a given TrieNode, else false
    // pre: node exists, pre is all lowercase
    // post: node is unchanged
    bool isPrefix(const std::string& pre) const;

    // print
    // prints all words starting at the given TrieNode. str stores all previous letters
    // pre: node exists, str is all lowercase
    // post: node is unchanged
    void print(const std::string& str) const;

    // count
    // returns a count of all the nodes in the sub-Trie that end a word
    // pre: node exists
    // post: node is unchanged
    size_t wordCount() const;

    void subTrie(Knowledge);

    void shave(size_t level);

    size_t leafCount() const;

    void tidy(TrieNode* parent);

    void addToList(std::string prefix, std::list<std::string>* myList) const;

    friend class Trie;
};


#endif //TRIENODE_H
