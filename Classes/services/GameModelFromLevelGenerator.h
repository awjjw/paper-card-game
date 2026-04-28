#pragma once

#include "configs/models/LevelConfig.h"
#include "models/GameModel.h"

namespace cardgame {

/**
 * Converts static level config into the mutable runtime model.
 * It also derives blocker relationships and initial interactable states.
 */
class GameModelFromLevelGenerator final {
public:
    /**
     * Builds a runtime game model from the provided level config.
     */
    static GameModel generateGameModel(const LevelConfig& levelConfig);

    /**
     * Recomputes face-up and interactable states from the current runtime data.
     */
    static void refreshRuntimeState(GameModel& gameModel);
};

}  // namespace cardgame
