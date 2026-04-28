#include "controllers/GameController.h"

#include "configs/loaders/LevelConfigLoader.h"
#include "services/GameModelFromLevelGenerator.h"

namespace cardgame {

GameController::GameController(GameView* gameView) : _gameView(gameView) {
    bindViewCallbacks();
}

bool GameController::startGame(const std::string& levelConfigPath, const std::string& levelTitle) {
    if (_gameView == nullptr) {
        return false;
    }

    LevelConfig levelConfig;
    if (!LevelConfigLoader::loadLevelConfig(levelConfigPath, levelConfig)) {
        return false;
    }

    _gameModel = std::make_unique<GameModel>(GameModelFromLevelGenerator::generateGameModel(levelConfig));
    _undoManager = std::make_unique<UndoManager>();
    _cardController = std::make_unique<CardController>(_gameModel.get(), _undoManager.get());
    _currentLevelPath = levelConfigPath;
    _currentLevelTitle = levelTitle;
    _inputLocked = false;
    _gameView->buildFromModel(*_gameModel);
    _gameView->setLevelTitle(levelTitle);
    refreshHud();
    refreshUndoState();
    return true;
}

bool GameController::restartGame() {
    if (_currentLevelPath.empty()) {
        return false;
    }

    return startGame(_currentLevelPath, _currentLevelTitle);
}

void GameController::bindViewCallbacks() {
    if (_gameView == nullptr) {
        return;
    }

    _gameView->setOnPlayfieldCardClick([this](int cardId) {
        handlePlayfieldCardClick(cardId);
    });
    _gameView->setOnHandCardClick([this](int cardId) {
        handleHandCardClick(cardId);
    });
    _gameView->setOnUndoClick([this]() {
        handleUndoClick();
    });
}

void GameController::handlePlayfieldCardClick(int cardId) {
    if (_inputLocked || _cardController == nullptr || _gameModel == nullptr) {
        return;
    }

    const MoveResult result = _cardController->handlePlayfieldCardClick(cardId);
    if (!result.success) {
        return;
    }

    _inputLocked = true;
    _gameView->animateMoveToTray(result, *_gameModel, [this]() {
        _inputLocked = false;
        refreshHud();
        refreshUndoState();
    });
}

void GameController::handleHandCardClick(int cardId) {
    if (_inputLocked || _cardController == nullptr || _gameModel == nullptr) {
        return;
    }

    const MoveResult result = _cardController->handleHandCardClick(cardId);
    if (!result.success) {
        return;
    }

    _inputLocked = true;
    _gameView->animateMoveToTray(result, *_gameModel, [this]() {
        _inputLocked = false;
        refreshHud();
        refreshUndoState();
    });
}

void GameController::handleUndoClick() {
    if (_inputLocked || _cardController == nullptr || _gameModel == nullptr) {
        return;
    }

    const UndoResult result = _cardController->undoLastMove();
    if (!result.success) {
        refreshUndoState();
        return;
    }

    _inputLocked = true;
    _gameView->animateUndo(result, *_gameModel, [this]() {
        _inputLocked = false;
        refreshHud();
        refreshUndoState();
    });
}

void GameController::refreshUndoState() const {
    if (_gameView == nullptr || _cardController == nullptr) {
        return;
    }

    _gameView->setUndoEnabled(_cardController->canUndo());
}

void GameController::refreshHud() const {
    if (_gameView == nullptr || _gameModel == nullptr) {
        return;
    }

    _gameView->setRemainingPlayfieldCount(_gameModel->getRemainingPlayfieldCardCount());
    _gameView->setStockCount(_gameModel->getRemainingHandCardCount());

    if (_gameModel->getRemainingPlayfieldCardCount() == 0) {
        _gameView->setStatusText(u8"\u901a\u5173\u6210\u529f");
        return;
    }

    _gameView->setStatusText("");
}

}  // namespace cardgame
