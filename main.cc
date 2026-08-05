#include <iostream>
#include <string>
#include "Chess.h"

int main() {
    Board game;
    std::string choice;
    bool keepPlaying = true;

    std::cout << "=================================\n";
    std::cout << "         CHESS GAME C++          \n";
    std::cout << "=================================\n";

    while (keepPlaying) {
        game.setBoard();
        while (game.playGame());

        std::cout << "Play again? (y/n): ";
        std::cin >> choice;
        if (choice != "y" && choice != "Y") {
            keepPlaying = false;
        }
    }

    return 0;
}