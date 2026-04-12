#include "Game.hpp"
#include <iostream>
#include <stdexcept>

int main() {
    try {
        Game game;
        game.run();
    } catch(std::runtime_error& e) {
        std::cerr << "Opps! " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
