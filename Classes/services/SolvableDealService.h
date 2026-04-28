#pragma once

#include "models/GameModel.h"

namespace cardgame {

/**
 * Legacy helper kept only to avoid stale generated-project references.
 * Runtime level generation no longer invokes this service.
 */
class SolvableDealService final {
public:
    /**
     * Applies a random solvable deal to the provided game model.
     * The method is no longer called by the fixed-level flow.
     */
    static void applyRandomSolvableDeal(GameModel& gameModel);
};

}  // namespace cardgame
