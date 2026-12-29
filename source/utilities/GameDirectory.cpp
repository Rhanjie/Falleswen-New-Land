#include "GameDirectory.h"

std::optional<std::filesystem::path> findGameDirectory(std::filesystem::path directory)
{
    while (true)
    {
        if (std::filesystem::exists(directory / "assets" / "default.png"))
            return directory;

        if (directory == directory.parent_path())
            return std::nullopt;

        directory = directory.parent_path();
    }
}
