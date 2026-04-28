#pragma once

#include <string>

#include "models/CardModel.h"
#include "models/GameModel.h"
#include "models/UndoModel.h"

namespace cardgame {

/**
 * Serializes and deserializes model-layer state as JSON strings.
 * The helpers keep save/restore support close to the runtime data structures.
 */
class ModelSerialization final {
public:
    /**
     * Serializes a card model into a JSON string.
     */
    static std::string serialize(const CardModel& cardModel);

    /**
     * Deserializes a card model from a JSON string.
     */
    static bool deserialize(const std::string& jsonText, CardModel& output);

    /**
     * Serializes a single undo record into a JSON string.
     */
    static std::string serialize(const UndoModel& undoModel);

    /**
     * Deserializes a single undo record from a JSON string.
     */
    static bool deserialize(const std::string& jsonText, UndoModel& output);

    /**
     * Serializes the full runtime game state into a JSON string.
     */
    static std::string serialize(const GameModel& gameModel);

    /**
     * Deserializes the full runtime game state from a JSON string.
     */
    static bool deserialize(const std::string& jsonText, GameModel& output);
};

}  // namespace cardgame
