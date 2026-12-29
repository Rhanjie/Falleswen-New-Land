#ifndef FALLESWEN_GAMEDIRECTORY_H
#define FALLESWEN_GAMEDIRECTORY_H

#include <filesystem>
#include <optional>

std::optional<std::filesystem::path> findGameDirectory(std::filesystem::path directory);


#endif //FALLESWEN_GAMEDIRECTORY_H