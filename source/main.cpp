#include "GameManager.h"
#include "utilities/GameDirectory.h"

int main(int argc, char* argv[]) {
    const auto exeDirectory = std::filesystem::absolute(argv[0]).parent_path();
    const auto gameDirectory = findGameDirectory(exeDirectory);

    if (!gameDirectory)
    {
        std::cerr << "Could not find the game directory!" << std::endl;
        return 1;
    }

    std::filesystem::current_path(*gameDirectory);

    std::srand(10000);

    auto *manager = new GameManager(1280, 720, "Falleswen - New Land");
    manager->runGame();

    return 0;
}
