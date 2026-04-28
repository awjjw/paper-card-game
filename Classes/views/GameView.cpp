#include "views/GameView.h"

#include <algorithm>

#include "configs/models/CardResConfig.h"
#include "views/CardView.h"

namespace cardgame {

namespace {

constexpr int kDesignWidth = 1080;
constexpr int kDesignHeight = 2080;
constexpr int kBottomAreaHeight = 580;
constexpr float kAnimationDuration = 0.22F;
constexpr float kHudTopY = 2010.0F;
constexpr char kUiFont[] = "Microsoft YaHei";

cocos2d::Vec2 toVec2(const Point& point) {
    return {point.x, point.y};
}

Point resolveStockSlotAnchor(const GameModel& gameModel) {
    if (gameModel.handCardIds.empty()) {
        return {250.0F, 220.0F};
    }

    const CardModel* firstCard = gameModel.findCard(gameModel.handCardIds.front());
    if (firstCard == nullptr) {
        return {250.0F, 220.0F};
    }

    return firstCard->homePosition;
}

void drawRectOutline(cocos2d::DrawNode* node,
                     const cocos2d::Vec2& center,
                     const Size& size,
                     const cocos2d::Color4F& color) {
    const cocos2d::Vec2 points[] = {
        cocos2d::Vec2(center.x - size.width * 0.5F, center.y - size.height * 0.5F),
        cocos2d::Vec2(center.x + size.width * 0.5F, center.y - size.height * 0.5F),
        cocos2d::Vec2(center.x + size.width * 0.5F, center.y + size.height * 0.5F),
        cocos2d::Vec2(center.x - size.width * 0.5F, center.y + size.height * 0.5F),
    };
    node->drawPolygon(points, 4, cocos2d::Color4F(0.0F, 0.0F, 0.0F, 0.0F), 4.0F, color);
}

void configureButton(cocos2d::ui::Button* button,
                     const cocos2d::Vec2& position,
                     const cocos2d::Size& size,
                     const std::string& title) {
    button->setScale9Enabled(true);
    button->setContentSize(size);
    button->setTitleFontName(kUiFont);
    button->setTitleFontSize(30.0F);
    button->setTitleText(title);
    button->setPosition(position);
    button->setColor(cocos2d::Color3B(230, 176, 80));
    button->setTitleColor(cocos2d::Color3B(88, 49, 18));
}

cocos2d::Label* createHudLabel(const std::string& text,
                               float fontSize,
                               const cocos2d::Vec2& position,
                               const cocos2d::Color3B& color,
                               const cocos2d::Vec2& anchorPoint) {
    auto* label = cocos2d::Label::createWithSystemFont(text, kUiFont, fontSize);
    label->setAnchorPoint(anchorPoint);
    label->setPosition(position);
    label->setColor(color);
    return label;
}

cocos2d::LayerColor* createHudChip(const cocos2d::Size& size, const cocos2d::Vec2& position) {
    auto* chip =
        cocos2d::LayerColor::create(cocos2d::Color4B(72, 39, 26, 168), size.width, size.height);
    chip->setIgnoreAnchorPointForPosition(false);
    chip->setAnchorPoint(cocos2d::Vec2::ANCHOR_MIDDLE);
    chip->setPosition(position);
    return chip;
}

}  // namespace

void GameView::buildFromModel(const GameModel& gameModel) {
    clearCardViews();
    ensureCardViews(gameModel);
    refresh(gameModel, true);
}

void GameView::refresh(const GameModel& gameModel, bool syncPositions) {
    ensureCardViews(gameModel);
    for (const CardModel& card : gameModel.cards) {
        refreshCard(gameModel, card, syncPositions);
    }

    refreshSlots(gameModel);
}

void GameView::animateMoveToTray(const MoveResult& moveResult,
                                 const GameModel& gameModel,
                                 const std::function<void()>& onComplete) {
    refresh(gameModel, true);
    CardView* movedCardView = findCardView(moveResult.movedCardId);
    if (movedCardView == nullptr) {
        if (onComplete) {
            onComplete();
        }
        return;
    }

    movedCardView->stopAllActions();
    movedCardView->setPosition(toVec2(moveResult.fromPosition));
    movedCardView->runAction(cocos2d::Sequence::create(
        cocos2d::MoveTo::create(kAnimationDuration, toVec2(moveResult.toPosition)),
        cocos2d::CallFunc::create([this, &gameModel, onComplete]() {
            refresh(gameModel, true);
            if (onComplete) {
                onComplete();
            }
        }),
        nullptr));
}

void GameView::animateUndo(const UndoResult& undoResult,
                           const GameModel& gameModel,
                           const std::function<void()>& onComplete) {
    refresh(gameModel, true);
    CardView* movedCardView = findCardView(undoResult.movedCardId);
    if (movedCardView == nullptr) {
        if (onComplete) {
            onComplete();
        }
        return;
    }

    movedCardView->stopAllActions();
    movedCardView->setLocalZOrder(2000);
    movedCardView->setPosition(toVec2(undoResult.fromPosition));
    movedCardView->runAction(cocos2d::Sequence::create(
        cocos2d::MoveTo::create(kAnimationDuration, toVec2(undoResult.toPosition)),
        cocos2d::CallFunc::create([this, &gameModel, onComplete]() {
            refresh(gameModel, true);
            if (onComplete) {
                onComplete();
            }
        }),
        nullptr));
}

void GameView::setOnPlayfieldCardClick(const std::function<void(int)>& callback) {
    _onPlayfieldCardClick = callback;
}

void GameView::setOnHandCardClick(const std::function<void(int)>& callback) {
    _onHandCardClick = callback;
}

void GameView::setOnUndoClick(const std::function<void()>& callback) {
    _onUndoClick = callback;
    if (_undoButton != nullptr) {
        _undoButton->addClickEventListener([this](cocos2d::Ref*) {
            if (_onUndoClick) {
                _onUndoClick();
            }
        });
    }
}

void GameView::setOnRestartClick(const std::function<void()>& callback) {
    _onRestartClick = callback;
    if (_restartButton != nullptr) {
        _restartButton->addClickEventListener([this](cocos2d::Ref*) {
            if (_onRestartClick) {
                _onRestartClick();
            }
        });
    }
}

void GameView::setOnOpenLevelSelectClick(const std::function<void()>& callback) {
    _onOpenLevelSelectClick = callback;
    if (_levelButton != nullptr) {
        _levelButton->addClickEventListener([this](cocos2d::Ref*) {
            if (_onOpenLevelSelectClick) {
                _onOpenLevelSelectClick();
            }
        });
    }
}

void GameView::setUndoEnabled(bool enabled) {
    if (_undoButton == nullptr) {
        return;
    }

    _undoButton->setEnabled(enabled);
    _undoButton->setBright(enabled);
    _undoButton->setOpacity(enabled ? 255 : 150);
}

void GameView::setLevelTitle(const std::string& title) {
    if (_levelTitleLabel != nullptr) {
        _levelTitleLabel->setString(title);
    }
}

void GameView::setRemainingPlayfieldCount(int count) {
    if (_remainingLabel != nullptr) {
        _remainingLabel->setString(u8"\u684c\u9762\u5269\u4f59 " + std::to_string(count));
    }
}

void GameView::setStockCount(int count) {
    if (_stockLabel != nullptr) {
        _stockLabel->setString(u8"\u5907\u7528\u724c " + std::to_string(count));
    }
}

void GameView::setStatusText(const std::string& text) {
    if (_statusLabel != nullptr) {
        _statusLabel->setString(text);
    }
}

bool GameView::init() {
    if (!LayerColor::initWithColor(cocos2d::Color4B(125, 125, 125, 255), kDesignWidth, kDesignHeight)) {
        return false;
    }

    buildStaticUi();
    return true;
}

void GameView::buildStaticUi() {
    buildBackgroundAreas();
    buildHeaderHud();
    buildBottomHud();
    buildActionButtons();

    _statusLabel = createHudLabel("",
                                  36.0F,
                                  cocos2d::Vec2(540.0F, 640.0F),
                                  cocos2d::Color3B(255, 244, 191),
                                  cocos2d::Vec2::ANCHOR_MIDDLE);
    addChild(_statusLabel, 4);

    _stockSlot = cocos2d::DrawNode::create();
    addChild(_stockSlot, 2);

    _traySlot = cocos2d::DrawNode::create();
    addChild(_traySlot, 2);

    _cardRoot = cocos2d::Node::create();
    addChild(_cardRoot, 5);
}

void GameView::buildBackgroundAreas() {
    auto* playfieldArea = cocos2d::LayerColor::create(cocos2d::Color4B(176, 127, 70, 255),
                                                      kDesignWidth - 80,
                                                      kDesignHeight - kBottomAreaHeight - 80);
    playfieldArea->setIgnoreAnchorPointForPosition(false);
    playfieldArea->setAnchorPoint(cocos2d::Vec2::ANCHOR_TOP_LEFT);
    playfieldArea->setPosition(cocos2d::Vec2(40.0F, kDesignHeight - 40.0F));
    addChild(playfieldArea);

    auto* bottomArea =
        cocos2d::LayerColor::create(cocos2d::Color4B(154, 35, 160, 255), kDesignWidth - 80, kBottomAreaHeight);
    bottomArea->setIgnoreAnchorPointForPosition(false);
    bottomArea->setAnchorPoint(cocos2d::Vec2::ANCHOR_BOTTOM_LEFT);
    bottomArea->setPosition(cocos2d::Vec2(40.0F, 40.0F));
    addChild(bottomArea);
}

void GameView::buildHeaderHud() {
    auto* levelChip = createHudChip(cocos2d::Size(230.0F, 78.0F), cocos2d::Vec2(170.0F, kHudTopY));
    addChild(levelChip, 2);

    auto* remainChip = createHudChip(cocos2d::Size(260.0F, 78.0F), cocos2d::Vec2(470.0F, kHudTopY));
    addChild(remainChip, 2);

    auto* stockChip = createHudChip(cocos2d::Size(220.0F, 78.0F), cocos2d::Vec2(750.0F, kHudTopY));
    addChild(stockChip, 2);

    _levelTitleLabel = createHudLabel(u8"\u5173\u5361",
                                      34.0F,
                                      cocos2d::Vec2(70.0F, kHudTopY),
                                      cocos2d::Color3B(255, 245, 220),
                                      cocos2d::Vec2::ANCHOR_MIDDLE_LEFT);
    addChild(_levelTitleLabel, 3);

    _remainingLabel = createHudLabel(u8"\u684c\u9762\u5269\u4f59 0",
                                     30.0F,
                                     cocos2d::Vec2(360.0F, kHudTopY),
                                     cocos2d::Color3B(255, 245, 220),
                                     cocos2d::Vec2::ANCHOR_MIDDLE_LEFT);
    addChild(_remainingLabel, 3);

    _stockLabel = createHudLabel(u8"\u5907\u7528\u724c 0",
                                 30.0F,
                                 cocos2d::Vec2(650.0F, kHudTopY),
                                 cocos2d::Color3B(255, 245, 220),
                                 cocos2d::Vec2::ANCHOR_MIDDLE_LEFT);
    addChild(_stockLabel, 3);
}

void GameView::buildBottomHud() {
    addChild(createHudLabel(u8"\u5907\u7528\u724c\u5806",
                            34.0F,
                            cocos2d::Vec2(260.0F, 505.0F),
                            cocos2d::Color3B(255, 250, 236),
                            cocos2d::Vec2::ANCHOR_MIDDLE),
             3);

    addChild(createHudLabel(u8"\u5e95\u724c\u5806",
                            34.0F,
                            cocos2d::Vec2(700.0F, 505.0F),
                            cocos2d::Color3B(255, 250, 236),
                            cocos2d::Vec2::ANCHOR_MIDDLE),
             3);

    addChild(createHudLabel(u8"\u70b9\u51fb\u5dee 1 \u7684\u7ffb\u5f00\u724c\u6216\u62bd\u53d6\u5907\u7528\u724c",
                            28.0F,
                            cocos2d::Vec2(540.0F, 560.0F),
                            cocos2d::Color3B(255, 236, 181),
                            cocos2d::Vec2::ANCHOR_MIDDLE),
             3);
}

void GameView::buildActionButtons() {
    _undoButton = cocos2d::ui::Button::create();
    configureButton(_undoButton, cocos2d::Vec2(930.0F, 230.0F), cocos2d::Size(170.0F, 80.0F), u8"\u56de\u9000");
    addChild(_undoButton, 3);

    _restartButton = cocos2d::ui::Button::create();
    configureButton(_restartButton, cocos2d::Vec2(930.0F, 335.0F), cocos2d::Size(170.0F, 70.0F), u8"\u91cd\u5f00");
    addChild(_restartButton, 3);

    _levelButton = cocos2d::ui::Button::create();
    configureButton(_levelButton, cocos2d::Vec2(930.0F, 425.0F), cocos2d::Size(170.0F, 70.0F), u8"\u9009\u5173");
    addChild(_levelButton, 3);
}

void GameView::refreshSlots(const GameModel& gameModel) {
    const Size cardSize = CardResConfig::getCardSize();

    _traySlot->clear();
    drawRectOutline(_traySlot, toVec2(gameModel.trayPosition), cardSize, cocos2d::Color4F(1.0F, 0.92F, 0.50F, 1.0F));

    _stockSlot->clear();
    const Point stockAnchor = resolveStockSlotAnchor(gameModel);
    const cocos2d::Vec2 stockCenter(stockAnchor.x + 20.0F, stockAnchor.y);
    drawRectOutline(_stockSlot, stockCenter, cardSize, cocos2d::Color4F(0.96F, 0.89F, 1.0F, 1.0F));
}

void GameView::refreshCard(const GameModel& gameModel, const CardModel& cardModel, bool syncPosition) {
    CardView* cardView = findCardView(cardModel.cardId);
    if (cardView == nullptr) {
        return;
    }

    cardView->setLocalZOrder(resolveZOrder(gameModel, cardModel));
    cardView->applyState(cardModel, syncPosition);

    if (cardModel.currentArea == CardAreaType::Playfield && cardModel.isEnabled) {
        cardView->setClickHandler(true, _onPlayfieldCardClick);
        return;
    }

    if (cardModel.currentArea == CardAreaType::Hand && cardModel.isEnabled) {
        cardView->setClickHandler(true, _onHandCardClick);
        return;
    }

    cardView->setClickHandler(false, nullptr);
}

int GameView::resolveZOrder(const GameModel& gameModel, const CardModel& cardModel) const {
    if (cardModel.currentArea == CardAreaType::Tray) {
        const auto found = std::find(gameModel.trayCardIds.begin(), gameModel.trayCardIds.end(), cardModel.cardId);
        if (found == gameModel.trayCardIds.end()) {
            return 1000;
        }

        return 1000 + static_cast<int>(std::distance(gameModel.trayCardIds.begin(), found));
    }

    if (cardModel.currentArea == CardAreaType::Hand) {
        const auto found = std::find(gameModel.handCardIds.begin(), gameModel.handCardIds.end(), cardModel.cardId);
        if (found == gameModel.handCardIds.end()) {
            return 800;
        }

        return 800 + static_cast<int>(std::distance(gameModel.handCardIds.begin(), found));
    }

    return 100 + static_cast<int>(cardModel.currentPosition.y);
}

void GameView::ensureCardViews(const GameModel& gameModel) {
    for (const CardModel& card : gameModel.cards) {
        if (_cardViews.find(card.cardId) != _cardViews.end()) {
            continue;
        }

        CardView* cardView = CardView::create(card.cardId);
        cardView->configure(card.face, card.suit);
        _cardRoot->addChild(cardView);
        _cardViews[card.cardId] = cardView;
    }
}

void GameView::clearCardViews() {
    for (auto& pair : _cardViews) {
        if (pair.second != nullptr) {
            pair.second->removeFromParent();
        }
    }

    _cardViews.clear();
}

CardView* GameView::findCardView(int cardId) const {
    const auto found = _cardViews.find(cardId);
    if (found == _cardViews.end()) {
        return nullptr;
    }

    return found->second;
}

}  // namespace cardgame
