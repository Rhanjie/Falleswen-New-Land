#include "GameManager.h"

int main() {
    std::srand((unsigned int)std::time(nullptr));

    GameManager manager(1920, 1080, "Falleswen - New Land (Alpha 0.4)");
    manager.runGame();

    return 0;
}