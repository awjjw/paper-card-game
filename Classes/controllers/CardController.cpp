#include "controllers/CardController.h"

#include <algorithm>

#include "services/CardRuleService.h"
#include "services/GameModelFromLevelGenerator.h"

namespace cardgame {

CardController::CardController(GameModel* gameModel, UndoManager* undoManager)
    : _gameModel(gameModel), _undoManager(undoManager) {}

MoveResult CardController::handlePlayfieldCardClick(int cardId) {
    return moveCardToTray(cardId, MoveReason::PlayfieldMatch, true);
}

MoveResult CardController::handleHandCardClick(int cardId) {
    return moveCardToTray(cardId, MoveReason::HandReplace, false);
}

UndoResult CardController::undoLastMove() {
    UndoResult result;
    if (_gameModel == nullptr || _undoManager == nullptr) {
        return result;
    }

    UndoModel undoModel;
    if (!_undoManager->pop(undoModel)) {
        return result;
    }

    CardModel* card = _gameModel->findCard(undoModel.movedCardId);
    if (card == nullptr || _gameModel->trayCardIds.empty()) {
        return result;
    }

    const int currentTrayTopId = _gameModel->trayCardIds.back();
    if (currentTrayTopId != undoModel.movedCardId) {
        return result;
    }

    result.success = true;
    result.movedCardId = undoModel.movedCardId;
    result.fromPosition = card->currentPosition;
    result.toPosition = undoModel.previousPosition;

    _gameModel->trayCardIds.pop_back();
    card->currentArea = undoModel.previousArea;
    card->currentPosition = undoModel.previousPosition;

    GameModelFromLevelGenerator::refreshRuntimeState(*_gameModel);
    result.affectedCardIds = collectAffectedCardIds();
    return result;
}

bool CardController::canUndo() const {
    return _undoManager != nullptr && _undoManager->canUndo();
}

MoveResult CardController::moveCardToTray(int cardId, MoveReason moveReason, bool requireMatch) {
    MoveResult result;
    if (_gameModel == nullptr || _undoManager == nullptr) {
        return result;
    }

    CardModel* card = _gameModel->findCard(cardId);
    const CardModel* trayTopCard = _gameModel->findCard(_gameModel->getTrayTopCardId());
    if (card == nullptr || trayTopCard == nullptr || !card->isEnabled) {
        return result;
    }

    if (requireMatch && !CardRuleService::canMatch(card->face, trayTopCard->face)) {
        return result;
    }

    UndoModel undoModel;
    undoModel.movedCardId = cardId;
    undoModel.previousArea = card->currentArea;
    undoModel.previousPosition = card->currentPosition;
    undoModel.previousTrayTopCardId = trayTopCard->cardId;
    undoModel.moveReason = moveReason;
    _undoManager->push(undoModel);

    result.success = true;
    result.movedCardId = cardId;
    result.fromPosition = card->currentPosition;
    result.toPosition = _gameModel->trayPosition;
    result.moveReason = moveReason;

    card->currentArea = CardAreaType::Tray;
    card->currentPosition = _gameModel->trayPosition;
    _gameModel->trayCardIds.push_back(cardId);

    GameModelFromLevelGenerator::refreshRuntimeState(*_gameModel);
    result.affectedCardIds = collectAffectedCardIds();
    return result;
}

std::vector<int> CardController::collectAffectedCardIds() const {
    std::vector<int> cardIds;
    if (_gameModel == nullptr) {
        return cardIds;
    }

    cardIds.reserve(_gameModel->cards.size());
    for (const CardModel& card : _gameModel->cards) {
        cardIds.push_back(card.cardId);
    }

    std::sort(cardIds.begin(), cardIds.end());
    return cardIds;
}

}  // namespace cardgame
