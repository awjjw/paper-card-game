#pragma once

#include <vector>

#include "models/CardTypes.h"
#include "utils/GeometryTypes.h"

namespace cardgame {

/**
 * Runtime card state.
 * The model is intentionally cocos-free so the rule layer can be unit tested.
 */
struct CardModel {
    /**
     * Unique runtime identifier.
     */
    int cardId = 0;

    /**
     * Card face value.
     */
    CardFaceType face = CardFaceType::None;

    /**
     * Card suit.
     */
    CardSuitType suit = CardSuitType::None;

    /**
     * Original area defined by the level config.
     */
    CardAreaType homeArea = CardAreaType::None;

    /**
     * Current runtime area.
     */
    CardAreaType currentArea = CardAreaType::None;

    /**
     * Original configured position.
     */
    Point homePosition;

    /**
     * Current runtime position.
     */
    Point currentPosition;

    /**
     * Playfield card ids that must be removed before this card is exposed.
     */
    std::vector<int> blockedByIds;

    /**
     * Whether the front face should be rendered.
     */
    bool isFaceUp = false;

    /**
     * Whether the card is currently clickable.
     */
    bool isEnabled = false;
};

}  // namespace cardgame
