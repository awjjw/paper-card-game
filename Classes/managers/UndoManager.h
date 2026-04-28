#pragma once

#include <vector>

#include "models/UndoModel.h"

namespace cardgame {

/**
 * Stores ordered undo records for the current round.
 * It is owned by the controller layer and intentionally not implemented as a singleton.
 */
class UndoManager final {
public:
    /**
     * Clears all stored undo records.
     */
    void clear();

    /**
     * Pushes a new undo record.
     */
    void push(const UndoModel& undoModel);

    /**
     * Pops the latest undo record into output.
     * Returns false when there is no record to pop.
     */
    bool pop(UndoModel& output);

    /**
     * Returns whether undo is currently available.
     */
    bool canUndo() const;

private:
    std::vector<UndoModel> _undoRecords;
};

}  // namespace cardgame
