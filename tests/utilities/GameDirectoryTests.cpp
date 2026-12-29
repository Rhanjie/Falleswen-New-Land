#include <doctest/doctest.h>
#include "utilities/GameDirectory.h"

#include <fstream>

namespace fs = std::filesystem;

TEST_CASE("Game directory is found from nested build directory")
{
    const fs::path root = fs::temp_directory_path() / "falleswen-game-directory-test";

    fs::remove_all(root);
    fs::create_directories(root / "assets");
    fs::create_directories(root / "build" / "windows-debug");

    std::ofstream(root / "assets" / "default.png") << "test";

    CHECK(findGameDirectory(root / "build" / "windows-debug") == root);
    CHECK(findGameDirectory(root) == root);

    fs::remove_all(root);
}

TEST_CASE("Missing assets directory returns no path")
{
    CHECK_FALSE(findGameDirectory(fs::temp_directory_path().root_path()).has_value());
}