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
#include <iostream>

// Class Constructor
TrieNode::TrieNode(char c, bool b): val(c), contains(b), children()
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
        }
    }
    else
    {
        if(children[str[0] -'a'] == nullptr)
        {
            children[str[0] - 'a'] = new TrieNode(str[0], false);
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

