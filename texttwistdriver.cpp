// File name: texttwistdriver.cpp
// Author: Gabriel Diraviam
// userid: diraviga
// Email: gabriel.a.diraviam@vanderbilt.edu
// Class: CS2201 @ Vanderbilt U.
// Assignment Number: proj 10
// Description: main method for text twist game
// Honor statement: I pledge on my honor that I have neither given nor received any unauthorized
//                  aid.
// Last Changed:

#include <iostream>
#include "TextTwist.h"

int main()
{

    std::cout << "Welcome to the TEXT TWIST Solver." << std::endl;

    TextTwist twist;
    std::string letters;
    bool repeat;

    do{
        std::cout << "\nEnter the " << NUM_LETTERS << " letters of the Text Twist game: "
                  << std::endl;

        repeat = false;
        std::cin >> letters;

        if (letters.length() != NUM_LETTERS)
        {
            std::cout << "ERROR: did not enter "<< NUM_LETTERS << " lowercase letters" << std::endl;
            repeat = true;
        }

        for (size_t i = 0; i < NUM_LETTERS && !repeat; i++)
        {
            if (!(letters[i] >= 'a' && letters[i] <= 'z'))
            {
                std::cout << "ERROR: invalid character entered" << std::endl;
                repeat = true;
            }
        }

    } while(repeat);

    twist.process(letters);
    twist.print();
}