#include "GameManager.h"

int main() {
    std::srand(std::time(0));
    
    GameManager manager(800, 600, "izoGame");
    manager.runGame();
    
    return 0;
}