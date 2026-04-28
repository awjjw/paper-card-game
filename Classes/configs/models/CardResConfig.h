#pragma once

#include <string>

#include "models/CardTypes.h"
#include "utils/GeometryTypes.h"

namespace cardgame {

/**
 * Static resource layout and asset path rules for card rendering.
 */
class CardResConfig final {
public:
    /**
     * Returns the front-card size defined by the provided PNG resources.
     */
    static Size getCardSize();

    /**
     * Returns the common front-card background path.
     */
    static std::string getFrontBackgroundPath();

    /**
     * Returns the small corner number path for a given face and suit.
     */
    static std::string getSmallNumberPath(CardFaceType face, CardSuitType suit);

    /**
     * Returns the large center number path for a given face and suit.
     */
    static std::string getBigNumberPath(CardFaceType face, CardSuitType suit);

    /**
     * Returns the suit symbol path for a given suit.
     */
    static std::string getSuitPath(CardSuitType suit);
};

}  // namespace cardgame
