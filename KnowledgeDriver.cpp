
#include <filesystem>
#include <iostream>
#include "Knowledge.h"
#include "Trie.h"

int main() {
    Knowledge know1(5);
    know1.print();
    std::cout << std::endl;

    know1.update("arise", "RYRYY");
    know1.print();
    std::cout << std::endl;

    know1.update("route", "GRYRY");
    know1.print();
    std::cout << std::endl;

    know1.update("rules", "GYRYG");
    know1.print();
    std::cout << std::endl;

    Knowledge know2 = know1.subKnowledge(1);
    know2.print();
    std::cout << std::endl;

    Trie words;
    words.loadFromFile("ospd.txt");
    std::cout << "word count: " << words.wordCount() << std::endl;
    std::cout << "leaf count: " << words.leafCount() << std::endl;
    std::cout << std::endl;

    words.shave(5);
    std::cout << "word count: " << words.wordCount() << std::endl;
    std::cout << "leaf count: " << words.leafCount() << std::endl;
    std::cout << std::endl;

    words.tidy();
    std::cout << "word count: " << words.wordCount() << std::endl;
    std::cout << "leaf count: " << words.leafCount() << std::endl;
    std::cout << std::endl;

    words.subTrie(know1);
    std::cout << words.wordCount() << std::endl;
    words.print();

}
