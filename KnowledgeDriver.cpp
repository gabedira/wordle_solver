
#include <filesystem>
#include <iostream>
#include "Knowledge.h"
#include "Trie.h"

int main() {
    Knowledge know1(5);
    know1.print();
    std::cout << std::endl;

    know1.update("realm", "YYYRR");
    know1.print();
    std::cout << std::endl;

    know1.update("hater", "RYRYY");
    know1.print();
    std::cout << std::endl;

    know1.update("speak", "RRYYR");
    know1.print();
    std::cout << std::endl;


    // Knowledge know2 = know1.subKnowledge(1, 'a'-1);
    // Knowledge know3 = know1.subKnowledge(1, 'e');
    // Knowledge know4 = know1.subKnowledge(1, 'f');
    // know2.print();
    // know3.print();
    // know4.print();
    // std::cout << std::endl;

    Trie words;
    words.loadFromFile("ospd.txt");
    std::cout << "word count: " << words.wordCount() << std::endl;
    std::cout << "leaf count: " << words.leafCount() << std::endl;
    std::cout << std::endl;



    words.shave(5);
    std::cout << "word count: " << words.wordCount() << std::endl;
    std::cout << "leaf count: " << words.leafCount() << std::endl;
    std::cout << std::endl;

    words.subTrie(know1);
    std::cout << words.wordCount() << std::endl;
    words.print();

    auto myList = words.getList();
    for (std::string c : myList) {
        std::cout << c << std::endl;
    }

    // Testing Colors
    // std::cout << "\033[1;33;44mBold yellow on blue\033[0m\n";

}
