#include "configloader.h"
#include "game.h"
#include <iostream>

int main() {
    if (!ConfigLoader::getInstance().load("data/config/config.json")) {
        std::cerr << "Failed to load config.json" << std::endl;
        return 1;
    }
    Game game;
    game.run();
    return 0;
}