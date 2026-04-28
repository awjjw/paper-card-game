#pragma once

#include <vector>

#include "models/CardTypes.h"
#include "utils/GeometryTypes.h"

namespace cardgame {

/**
 * Static card definition loaded from level JSON.
 */
struct LevelCardConfig {
    int cardId = 0;
    CardFaceType face = CardFaceType::None;
    CardSuitType suit = CardSuitType::None;
    Point position;
};

/**
 * Static level definition used to build the runtime game model.
 */
struct LevelConfig {
    std::vector<LevelCardConfig> playfieldCards;
    std::vector<LevelCardConfig> handCards;
    LevelCardConfig trayCard;
};

}  // namespace cardgame
