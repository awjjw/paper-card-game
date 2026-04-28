#pragma once

#include <vector>

#include "managers/UndoManager.h"
#include "models/GameModel.h"

namespace cardgame {

/**
 * View command for a successful card move into the tray.
 */
struct MoveResult {
    bool success = false;
    int movedCardId = 0;
    Point fromPosition;
    Point toPosition;
    MoveReason moveReason = MoveReason::None;
    std::vector<int> affectedCardIds;
};

/**
 * View command for a successful undo action.
 */
struct UndoResult {
    bool success = false;
    int movedCardId = 0;
    Point fromPosition;
    Point toPosition;
    std::vector<int> affectedCardIds;
};

/**
 * Handles core card interactions without depending on the view layer.
 */
class CardController final {
public:
    /**
     * Creates a controller operating on the provided game model and undo manager.
     */
    CardController(GameModel* gameModel, UndoManager* undoManager);

    /**
     * Tries to match a playfield card with the current tray top.
     */
    MoveResult handlePlayfieldCardClick(int cardId);

    /**
     * Tries to move a hand-area card into the tray without a match check.
     */
    MoveResult handleHandCardClick(int cardId);

    /**
     * Reverts the latest successful move.
     */
    UndoResult undoLastMove();

    /**
     * Returns whether the controller currently has an undo record to consume.
     */
    bool canUndo() const;

private:
    /**
     * Shared move routine for playfield and hand interactions.
     */
    MoveResult moveCardToTray(int cardId, MoveReason moveReason, bool requireMatch);

    /**
     * Returns all ids that should be refreshed in the view after a state change.
     */
    std::vector<int> collectAffectedCardIds() const;

    GameModel* _gameModel = nullptr;
    UndoManager* _undoManager = nullptr;
};

}  // namespace cardgame
