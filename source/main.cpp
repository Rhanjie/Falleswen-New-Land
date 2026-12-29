#include "GameManager.h"

int main() {
    std::srand(10000);

    GameManager *manager = new GameManager(1280, 720, "Falleswen - New Land (Alpha 0.6)");
    manager->runGame();

    return 0;
}