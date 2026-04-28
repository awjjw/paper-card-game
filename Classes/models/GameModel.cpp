#include "models/GameModel.h"

namespace cardgame {

CardModel* GameModel::findCard(int cardId) {
    const auto found = _indexById.find(cardId);
    if (found == _indexById.end()) {
        return nullptr;
    }

    return &cards[found->second];
}

const CardModel* GameModel::findCard(int cardId) const {
    const auto found = _indexById.find(cardId);
    if (found == _indexById.end()) {
        return nullptr;
    }

    return &cards[found->second];
}

void GameModel::rebuildIndex() {
    _indexById.clear();
    for (std::size_t index = 0; index < cards.size(); ++index) {
        _indexById[cards[index].cardId] = index;
    }
}

int GameModel::getTrayTopCardId() const {
    if (trayCardIds.empty()) {
        return 0;
    }

    return trayCardIds.back();
}

int GameModel::getHandTopCardId() const {
    for (auto it = handCardIds.rbegin(); it != handCardIds.rend(); ++it) {
        const CardModel* card = findCard(*it);
        if (card != nullptr && card->currentArea == CardAreaType::Hand) {
            return card->cardId;
        }
    }

    return 0;
}

int GameModel::getRemainingPlayfieldCardCount() const {
    int count = 0;
    for (int cardId : playfieldCardIds) {
        const CardModel* card = findCard(cardId);
        if (card != nullptr && card->currentArea == CardAreaType::Playfield) {
            ++count;
        }
    }

    return count;
}

int GameModel::getRemainingHandCardCount() const {
    int count = 0;
    for (int cardId : handCardIds) {
        const CardModel* card = findCard(cardId);
        if (card != nullptr && card->currentArea == CardAreaType::Hand) {
            ++count;
        }
    }

    return count;
}

}  // namespace cardgame
