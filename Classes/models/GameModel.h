#pragma once

#include <unordered_map>
#include <vector>

#include "models/CardModel.h"
#include "utils/GeometryTypes.h"

namespace cardgame {

/**
 * Runtime game state shared by controllers, managers and views.
 */
class GameModel final {
public:
    /**
     * Returns a mutable card pointer for the given id.
     */
    CardModel* findCard(int cardId);

    /**
     * Returns a read-only card pointer for the given id.
     */
    const CardModel* findCard(int cardId) const;

    /**
     * Rebuilds the internal lookup table after cards are populated.
     */
    void rebuildIndex();

    /**
     * Returns the current tray top card id, or 0 when there is no tray card.
     */
    int getTrayTopCardId() const;

    /**
     * Returns the current stock-top card id, or 0 when the stock is empty.
     */
    int getHandTopCardId() const;

    /**
     * Returns how many playfield cards are still on the table.
     */
    int getRemainingPlayfieldCardCount() const;

    /**
     * Returns how many stock cards are still available.
     */
    int getRemainingHandCardCount() const;

    /**
     * All cards in the level.
     */
    std::vector<CardModel> cards;

    /**
     * Playfield card ids in creation order.
     */
    std::vector<int> playfieldCardIds;

    /**
     * Hand card ids in creation order.
     */
    std::vector<int> handCardIds;

    /**
     * Ordered tray history. The last id is the current tray top.
     */
    std::vector<int> trayCardIds;

    /**
     * Shared tray position where moved cards stack up.
     */
    Point trayPosition;

    /**
     * Card size used for blocker derivation.
     */
    Size cardSize;

private:
    std::unordered_map<int, std::size_t> _indexById;
};

}  // namespace cardgame
