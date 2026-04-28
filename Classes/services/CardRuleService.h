#pragma once

#include "models/CardTypes.h"

namespace cardgame {

/**
 * Stateless rule checks for move validation.
 */
class CardRuleService final {
public:
    /**
     * Returns whether a playfield card can match the current tray top.
     */
    static bool canMatch(CardFaceType candidateFace, CardFaceType trayTopFace);
};

}  // namespace cardgame
