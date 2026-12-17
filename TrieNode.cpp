// File name: TrieNode.cpp
// Author: Gabriel Diraviam
// userid: diraviga
// Email: gabriel.a.diraviam@vanderbilt.edu
// Class: CS2201 @ Vanderbilt U.
// Assignment Number: proj 9
// Description: Method definitions for the TrieNode class
// Honor statement: I pledge on my honor that I have neither given nor received any unauthorized
//                  aid.
// Last Changed: 11/20/2019

#include "TrieNode.h"
#include <stdexcept>
#include <algorithm>
#include <complex>
#include <iostream>

#include "Knowledge.h"

// Class Constructor
TrieNode::TrieNode(char c, bool b): val(c), contains(b), children()
// ,parent(parent)
{ }

// Copy Constructor
// pre:  Class object, rhs, exists
// post: Object is initialized to be a copy of the parameter
TrieNode::TrieNode(const TrieNode& rhs): val(rhs.val), contains(rhs.contains), children()
{
    for (int i = 0; i < NUM_CHARS; i++)
    {
        if(rhs.children[i] != nullptr)
        {
             children[i] = new TrieNode(*rhs.children[i]);
             // children[i]-> parent = this;
        }
    }
}

// Class Destructor
// Destroys a TrieNode
// pre:  Class object exists
// post: Class object does not exist
TrieNode::~TrieNode()
{
    for(int i = 0; i < NUM_CHARS; i++)
    {
        if(children[i] != nullptr)
        {
            delete children[i];
            children[i] = nullptr;
        }
    }
}

// Assignment operator
// Assigns a TrieNode to another
// pre: both class objects exist
// post: this class object gets assigned a copy of the parameter class object
const TrieNode& TrieNode::operator= (const TrieNode& rhs)
{
    if (this != &rhs)
    {
        TrieNode temp(rhs);
        std::swap(val, temp.val);
        std::swap(contains, temp.contains);
        std::swap(children, temp.children);
        // std::swap(parent, temp.parent);
    }
    return *this;
}

// Insert
// Inserts str starting with the given TrieNode. Creates new ones as needed, and sets the flag
// on the last node
// pre: node exists
// post str is inserted
void TrieNode::insert(const std::string& str)
{
    if (str.empty())
    {
        return;
    }
    if (str.length() == 1)
    {
        if (children[str[0] -'a'] != nullptr) //if that child node exists
        {
            children[str[0] - 'a']->contains = true;
        }
        else //if the child node does not exist, we make it then set it to true
        {
            children[str[0] - 'a'] = new TrieNode(str[0], true);
            // , this);
        }
    }
    else
    {
        if(children[str[0] -'a'] == nullptr)
        {
            children[str[0] - 'a'] = new TrieNode(str[0], false);
            // , this);
        }
        children[str[0] - 'a']->insert(str.substr(1));
    }
}

// isWord
// checks if str is in the sub-Trie starting at the given node. Otherwise returns false
// pre: node exists, str is all lowercase
// post: node is unchanged
bool TrieNode::isWord(const std::string& str) const
{
    if (str.empty())
    {
        return false;
    }

    if (children[str[0] - 'a'] == nullptr)
    {
        return false;
    }

    if (str.length() == 1)
    {
        return children[str[0] - 'a']->contains;
    }
    else
    {
        return children[str[0] - 'a']->isWord(str.substr(1));
    }
}

// isPrefix
// checks if pre is a prefix of a word in the sub-Trie starting at a given TrieNode, else false
// pre: node exists, pre is all lowercase
// post: node is unchanged
bool TrieNode::isPrefix(const std::string& pre) const
{
   if (pre.empty())
   {
       return true;
   }

   if (children[pre[0] - 'a'] == nullptr)
   {
       return false;
   }
   else
   {
       return children[pre[0] - 'a']->isPrefix(pre.substr(1));
   }

}

// print
// prints all words starting at the given TrieNode. str stores all previous letters
// pre: node exists, str is all lowercase
// post: node is unchanged
void TrieNode::print(const std::string& str) const
{
    if (contains)
    {
        std::cout << str << val << std::endl;
    }

    for (int i = 0; i < NUM_CHARS; i++)
    {
        if (children[i] != nullptr)
        {
            if (val != ' ')
            {
                children[i]->print(str + val);
            }
            else
            {
                children[i]->print(str);
            }
        }
    }

}

// count
// returns a count of all the nodes in the sub-Trie that end a word
// pre: node exists
// post: node is unchanged
size_t TrieNode::wordCount() const
{
    size_t total = 0;
    if (contains)
    {
        total++;
    }

    for (int i = 0; i < NUM_CHARS; i++)
    {
        if (children[i] != nullptr)
        {
            total += children[i]->wordCount();
        }
    }

    return total;
}

void TrieNode::subTrie(Knowledge knowledge) {
    size_t wordLength = knowledge.getWordLength();
    std::vector<bool> mustContain = knowledge.getBoolMustContains();

    size_t numContainsConstraints = 0;
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if(mustContain[i]) {
            numContainsConstraints++;
        }
    }

    if (numContainsConstraints > wordLength) {
        contains = false;
        for (size_t i = 0; i < NUM_CHARS; i++) {
            delete children[i];
            children[i] = nullptr;
        }
        return;
    }

    if (wordLength == 0) {
        contains = false;
        for (size_t i = 0; i < NUM_CHARS; i++) {
            delete children[i];
            children[i] = nullptr;
        }
        return;
    }

    if (wordLength == 1) {
        for (size_t i = 0; i < NUM_CHARS; i++) {
            delete children[i];
            children[i] = nullptr;
        }
        if (numContainsConstraints > 0 && !mustContain[val - 'a']) {
            contains = false;
        }
        return;
    }

    auto validNext = knowledge.getBoolPossibleAt(1);
    if (mustContain[val - 'a']) {
        for (size_t i = 0; i< NUM_CHARS; i++) {
            if (validNext[i] && children[i] != nullptr) {
                children[i]->subTrie(knowledge.subKnowledge(1, val));
            }else {
                delete children[i];
                children[i] = nullptr;
            }
        }
    }
    else {
        for (size_t i = 0; i< NUM_CHARS; i++) {
            if (validNext[i] && children[i] != nullptr) {
                children[i]->subTrie(knowledge.subKnowledge(1, 'a'-1));
            }else {
                delete children[i];
                children[i] = nullptr;
            }
        }
    }


    // std::vector<char> possibleLetters = knowledge.possibleAt(0);
    //
    // if(std::find(possibleLetters.begin(), possibleLetters.end(), this->val) == possibleLetters.end()) {
    //     return nullptr;
    // }
}

void TrieNode::shave(size_t level) {
    if (level == 1) {
        for (size_t i = 0; i < NUM_CHARS; i++) {
            delete children[i];
            children[i] = nullptr;
        }
    }else {
        contains = false;
        for (size_t i = 0; i < NUM_CHARS; i++) {
            if (children[i] != nullptr) {
                children[i]->shave(level -1);
            }
        }
    }
}

size_t TrieNode::leafCount() const{

    bool isLeaf = true;
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if (children[i] != nullptr) {
            isLeaf = false;
            break;
        }
    }
    if (isLeaf)
        return 1;

    size_t count = 0;
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if (children[i] != nullptr) {
            count += children[i]->leafCount();
        }
    }
    return count;
}

void TrieNode::tidy(TrieNode* parent) {
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if (children[i] != nullptr) {
            children[i]->tidy(this);
        }
    }

    if (contains) {
        return;
    }

    if (parent == nullptr) {
        return;
    }

    bool noChildren = true;
    for (size_t i = 0; i < NUM_CHARS; i++) {
        if (children[i] != nullptr) {
            noChildren = false;
            break;
        }
    }

    if (noChildren) {
        parent->children[val - 'a'] = nullptr;
        delete this;
    }
}

void TrieNode::addToList(std::string prefix, std::list<std::string>* myList) const {
    if (contains) {
        myList->push_back(prefix);
    }
    for (char c = 'a'; c <= 'z'; c++) {
        if (children[c - 'a'] != nullptr) {
            children[c - 'a']->addToList(prefix + c, myList);
        }
    }
}
