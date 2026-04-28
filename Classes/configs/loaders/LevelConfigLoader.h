#pragma once

#include <string>

#include "configs/models/LevelConfig.h"

namespace cardgame {

/**
 * Loads the sample level JSON into a strongly typed config object.
 */
class LevelConfigLoader final {
public:
    /**
     * Parses a level JSON file.
     * Returns true when the file is valid and output has been filled.
     */
    static bool loadLevelConfig(const std::string& filePath, LevelConfig& output);
};

}  // namespace cardgame
