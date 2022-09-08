#include "GameManager.h"

int main() {
    std::srand((unsigned int)std::time(nullptr));

    int32_t X = 1280;
    int32_t Y = 720;
#ifdef _DEBUG
    X = 1600;
    Y = 900;
#endif
    GameManager *manager = new GameManager(X, Y, "Falleswen - New Land (Alpha 0.5)");
    manager->runGame();

    return 0;
}