#pragma once

#include "models/CardTypes.h"
#include "utils/GeometryTypes.h"

namespace cardgame {

/**
 * Single undo record for one card movement.
 */
struct UndoModel {
    /**
     * Card id that was moved.
     */
    int movedCardId = 0;

    /**
     * Area the card belonged to before the move.
     */
    CardAreaType previousArea = CardAreaType::None;

    /**
     * Position the card should return to during undo.
     */
    Point previousPosition;

    /**
     * Tray-top card id before the move happened.
     */
    int previousTrayTopCardId = 0;

    /**
     * Logical move category.
     */
    MoveReason moveReason = MoveReason::None;
};

}  // namespace cardgame
