#pragma once

#include <memory>
#include <string>

#include "controllers/CardController.h"
#include "views/GameView.h"

namespace cardgame {

/**
 * High-level game coordinator.
 * It loads the level, wires the callbacks and keeps the view synchronized.
 */
class GameController final {
public:
    /**
     * Creates a controller bound to the given view.
     */
    explicit GameController(GameView* gameView);

    /**
     * Loads the level and refreshes the view.
     */
    bool startGame(const std::string& levelConfigPath, const std::string& levelTitle);

    /**
     * Restarts the current level using the fixed level configuration.
     */
    bool restartGame();

private:
    /**
     * Connects view callbacks to controller handlers.
     */
    void bindViewCallbacks();

    /**
     * Handles playfield card clicks.
     */
    void handlePlayfieldCardClick(int cardId);

    /**
     * Handles hand card clicks.
     */
    void handleHandCardClick(int cardId);

    /**
     * Handles undo button presses.
     */
    void handleUndoClick();

    /**
     * Applies the latest undo availability to the view.
     */
    void refreshUndoState() const;

    /**
     * Refreshes the HUD from the current runtime model.
     */
    void refreshHud() const;

    /**
     * Prevents input while an animation is playing.
     */
    bool _inputLocked = false;

    /**
     * Bound gameplay view.
     */
    GameView* _gameView = nullptr;

    /**
     * Mutable runtime state for the active level.
     */
    std::unique_ptr<GameModel> _gameModel;

    /**
     * Undo stack for the active round.
     */
    std::unique_ptr<UndoManager> _undoManager;

    /**
     * Rule controller for card interactions.
     */
    std::unique_ptr<CardController> _cardController;

    /**
     * Resource path of the current level config.
     */
    std::string _currentLevelPath;

    /**
     * UI title for the current level.
     */
    std::string _currentLevelTitle;
};

}  // namespace cardgame
