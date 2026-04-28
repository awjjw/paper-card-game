#pragma once

#include <string>

#include "models/CardTypes.h"

namespace cardgame {

/**
 * Stateless helpers for suit / face conversion and match checks.
 */
class CardValueUtils final {
public:
    /**
     * Converts a face enum into a human-readable rank value from 1 to 13.
     */
    static int toRank(CardFaceType face);

    /**
     * Converts a rank value from 1 to 13 into a face enum.
     */
    static CardFaceType fromRank(int rank);

    /**
     * Converts a face enum into the asset token used by the provided PNG files.
     */
    static std::string toFaceToken(CardFaceType face);

    /**
     * Converts a suit enum into the asset token used by the provided PNG files.
     */
    static std::string toSuitToken(CardSuitType suit);

    /**
     * Returns whether the suit uses the red asset set.
     */
    static bool isRedSuit(CardSuitType suit);

    /**
     * Checks whether two faces differ by exactly one rank.
     */
    static bool isAdjacent(CardFaceType first, CardFaceType second);
};

}  // namespace cardgame
