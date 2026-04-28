#pragma once

#include <functional>
#include <string>
#include <unordered_map>

#include "cocos2d.h"
#include "ui/CocosGUI.h"

#include "controllers/CardController.h"
#include "models/GameModel.h"

namespace cardgame {

class CardView;

/**
 * Top-level gameplay view.
 * It owns card nodes, static UI and transition animations.
 */
class GameView final : public cocos2d::LayerColor {
public:
    /**
     * Creates the gameplay view layer.
     */
    CREATE_FUNC(GameView);

    /**
     * Builds or rebuilds the entire card tree from the runtime model.
     */
    void buildFromModel(const GameModel& gameModel);

    /**
     * Refreshes existing card views from the runtime model.
     */
    void refresh(const GameModel& gameModel, bool syncPositions);

    /**
     * Plays the forward move animation and then refreshes the final layout.
     */
    void animateMoveToTray(const MoveResult& moveResult,
                           const GameModel& gameModel,
                           const std::function<void()>& onComplete);

    /**
     * Plays the reverse undo animation and then refreshes the final layout.
     */
    void animateUndo(const UndoResult& undoResult,
                     const GameModel& gameModel,
                     const std::function<void()>& onComplete);

    /**
     * Sets the callback for clicking a playfield card.
     */
    void setOnPlayfieldCardClick(const std::function<void(int)>& callback);

    /**
     * Sets the callback for clicking a hand-area card.
     */
    void setOnHandCardClick(const std::function<void(int)>& callback);

    /**
     * Sets the callback for the undo button.
     */
    void setOnUndoClick(const std::function<void()>& callback);

    /**
     * Sets the callback for the restart button.
     */
    void setOnRestartClick(const std::function<void()>& callback);

    /**
     * Sets the callback for the level-select button.
     */
    void setOnOpenLevelSelectClick(const std::function<void()>& callback);

    /**
     * Enables or disables the undo button based on controller state.
     */
    void setUndoEnabled(bool enabled);

    /**
     * Updates the current level title shown in the HUD.
     */
    void setLevelTitle(const std::string& title);

    /**
     * Updates the remaining playfield-card counter.
     */
    void setRemainingPlayfieldCount(int count);

    /**
     * Updates the remaining stock-card counter.
     */
    void setStockCount(int count);

    /**
     * Updates the status message shown above the bottom area.
     */
    void setStatusText(const std::string& text);

private:
    /**
     * Initializes the layer and its static UI.
     */
    bool init() override;

    /**
     * Builds all static UI elements.
     */
    void buildStaticUi();

    /**
     * Builds the playfield and bottom background blocks.
     */
    void buildBackgroundAreas();

    /**
     * Builds the compact top HUD.
     */
    void buildHeaderHud();

    /**
     * Builds labels and hints in the bottom area.
     */
    void buildBottomHud();

    /**
     * Builds the action buttons on the right side.
     */
    void buildActionButtons();

    /**
     * Re-draws the stock and tray slot guides from the current model.
     */
    void refreshSlots(const GameModel& gameModel);

    /**
     * Applies model state to a single card view.
     */
    void refreshCard(const GameModel& gameModel, const CardModel& cardModel, bool syncPosition);

    /**
     * Returns the z-order used for the provided card.
     */
    int resolveZOrder(const GameModel& gameModel, const CardModel& cardModel) const;

    /**
     * Creates missing card views.
     */
    void ensureCardViews(const GameModel& gameModel);

    /**
     * Removes all current card views so another level can be loaded cleanly.
     */
    void clearCardViews();

    /**
     * Returns the stored view for a card id.
     */
    CardView* findCardView(int cardId) const;

    /**
     * Parent node for all runtime card views.
     */
    cocos2d::Node* _cardRoot = nullptr;

    /**
     * Outline for the tray slot.
     */
    cocos2d::DrawNode* _traySlot = nullptr;

    /**
     * Outline for the stock slot.
     */
    cocos2d::DrawNode* _stockSlot = nullptr;

    /**
     * Undo button.
     */
    cocos2d::ui::Button* _undoButton = nullptr;

    /**
     * Restart button.
     */
    cocos2d::ui::Button* _restartButton = nullptr;

    /**
     * Level-select button.
     */
    cocos2d::ui::Button* _levelButton = nullptr;

    /**
     * Current level title label.
     */
    cocos2d::Label* _levelTitleLabel = nullptr;

    /**
     * Remaining playfield-card counter.
     */
    cocos2d::Label* _remainingLabel = nullptr;

    /**
     * Remaining stock-card counter.
     */
    cocos2d::Label* _stockLabel = nullptr;

    /**
     * Status label for clear state and tips.
     */
    cocos2d::Label* _statusLabel = nullptr;

    /**
     * Stored card views keyed by card id.
     */
    std::unordered_map<int, CardView*> _cardViews;

    /**
     * Callback for enabled playfield cards.
     */
    std::function<void(int)> _onPlayfieldCardClick;

    /**
     * Callback for the clickable stock-top card.
     */
    std::function<void(int)> _onHandCardClick;

    /**
     * Callback for undo requests.
     */
    std::function<void()> _onUndoClick;

    /**
     * Callback for restart requests.
     */
    std::function<void()> _onRestartClick;

    /**
     * Callback for reopening level select.
     */
    std::function<void()> _onOpenLevelSelectClick;
};

}  // namespace cardgame
