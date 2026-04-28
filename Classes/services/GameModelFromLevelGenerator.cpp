#include "services/GameModelFromLevelGenerator.h"

#include <algorithm>
#include <cmath>

#include "configs/models/CardResConfig.h"
#include "services/CardRuleService.h"

namespace cardgame {

namespace {

CardModel createCardModel(const LevelCardConfig& cardConfig, CardAreaType areaType) {
    CardModel model;
    model.cardId = cardConfig.cardId;
    model.face = cardConfig.face;
    model.suit = cardConfig.suit;
    model.homeArea = areaType;
    model.currentArea = areaType;
    model.homePosition = cardConfig.position;
    model.currentPosition = cardConfig.position;
    return model;
}

bool overlapsAsBlocker(const CardModel& upper, const CardModel& lower, const Size& cardSize) {
    if (upper.homePosition.y <= lower.homePosition.y) {
        return false;
    }

    const float dx = std::abs(upper.homePosition.x - lower.homePosition.x);
    const float dy = std::abs(upper.homePosition.y - lower.homePosition.y);
    return dx < cardSize.width * 0.75F && dy < cardSize.height * 0.9F;
}

void populateBlockedBy(GameModel& gameModel) {
    for (int lowerCardId : gameModel.playfieldCardIds) {
        CardModel* lowerCard = gameModel.findCard(lowerCardId);
        if (lowerCard == nullptr) {
            continue;
        }

        lowerCard->blockedByIds.clear();
        for (int upperCardId : gameModel.playfieldCardIds) {
            if (upperCardId == lowerCardId) {
                continue;
            }

            const CardModel* upperCard = gameModel.findCard(upperCardId);
            if (upperCard != nullptr && overlapsAsBlocker(*upperCard, *lowerCard, gameModel.cardSize)) {
                lowerCard->blockedByIds.push_back(upperCardId);
            }
        }

        std::sort(lowerCard->blockedByIds.begin(), lowerCard->blockedByIds.end());
    }
}

bool hasLiveBlockers(const CardModel& cardModel, const GameModel& gameModel) {
    return std::any_of(cardModel.blockedByIds.begin(), cardModel.blockedByIds.end(), [&gameModel](int blockerId) {
        const CardModel* blocker = gameModel.findCard(blockerId);
        return blocker != nullptr && blocker->currentArea == CardAreaType::Playfield;
    });
}

}  // namespace

GameModel GameModelFromLevelGenerator::generateGameModel(const LevelConfig& levelConfig) {
    GameModel gameModel;
    gameModel.cardSize = CardResConfig::getCardSize();
    gameModel.trayPosition = levelConfig.trayCard.position;

    for (const LevelCardConfig& cardConfig : levelConfig.playfieldCards) {
        gameModel.cards.push_back(createCardModel(cardConfig, CardAreaType::Playfield));
        gameModel.playfieldCardIds.push_back(cardConfig.cardId);
    }

    for (const LevelCardConfig& cardConfig : levelConfig.handCards) {
        gameModel.cards.push_back(createCardModel(cardConfig, CardAreaType::Hand));
        gameModel.handCardIds.push_back(cardConfig.cardId);
    }

    CardModel trayCard = createCardModel(levelConfig.trayCard, CardAreaType::Tray);
    trayCard.currentPosition = gameModel.trayPosition;
    gameModel.cards.push_back(trayCard);
    gameModel.trayCardIds.push_back(levelConfig.trayCard.cardId);

    gameModel.rebuildIndex();
    populateBlockedBy(gameModel);
    refreshRuntimeState(gameModel);
    return gameModel;
}

void GameModelFromLevelGenerator::refreshRuntimeState(GameModel& gameModel) {
    const CardModel* trayTopCard = gameModel.findCard(gameModel.getTrayTopCardId());
    if (trayTopCard == nullptr) {
        return;
    }

    const int handTopCardId = gameModel.getHandTopCardId();
    for (CardModel& card : gameModel.cards) {
        if (card.currentArea == CardAreaType::Tray) {
            card.isFaceUp = true;
            card.isEnabled = false;
            card.currentPosition = gameModel.trayPosition;
            continue;
        }

        if (card.currentArea == CardAreaType::Hand) {
            card.isFaceUp = false;
            card.isEnabled = card.cardId == handTopCardId;
            continue;
        }

        const bool isCovered = hasLiveBlockers(card, gameModel);
        card.isFaceUp = !isCovered;
        card.isEnabled = card.isFaceUp && CardRuleService::canMatch(card.face, trayTopCard->face);
    }
}

}  // namespace cardgame
