#pragma once

#include <functional>

#include "cocos2d.h"

#include "models/CardModel.h"

namespace cardgame {

/**
 * Visual card component.
 * It renders front / back states and forwards click events to the outer view.
 */
class CardView final : public cocos2d::Node {
public:
    /**
     * Creates a card view for the provided card id.
     */
    static CardView* create(int cardId);

    /**
     * Applies static art for a given face and suit.
     */
    void configure(CardFaceType face, CardSuitType suit);

    /**
     * Applies runtime card state from the model.
     */
    void applyState(const CardModel& cardModel, bool syncPosition);

    /**
     * Assigns a click callback and toggles whether the card can be interacted with.
     */
    void setClickHandler(bool clickable, const std::function<void(int)>& onClick);

    /**
     * Returns the bound card id.
     */
    int getCardId() const;

private:
    /**
     * Initializes the view internals.
     */
    bool init(int cardId);

    /**
     * Returns true when a world-space touch point is inside this card.
     */
    bool hitTest(const cocos2d::Vec2& worldPoint) const;

    /**
     * Creates the front / back / highlight layers.
     */
    void buildNodes();

    int _cardId = 0;
    bool _clickable = false;
    std::function<void(int)> _onClick;
    CardFaceType _face = CardFaceType::None;
    CardSuitType _suit = CardSuitType::None;
    cocos2d::Node* _frontNode = nullptr;
    cocos2d::Node* _backNode = nullptr;
    cocos2d::DrawNode* _highlightNode = nullptr;
    cocos2d::EventListenerTouchOneByOne* _touchListener = nullptr;
};

}  // namespace cardgame
