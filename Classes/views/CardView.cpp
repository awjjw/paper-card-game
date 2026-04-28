#include "views/CardView.h"

#include "configs/models/CardResConfig.h"

namespace cardgame {

namespace {

constexpr float kCornerInset = 14.0F;

}  // namespace

CardView* CardView::create(int cardId) {
    CardView* view = new (std::nothrow) CardView();
    if (view != nullptr && view->init(cardId)) {
        view->autorelease();
        return view;
    }

    delete view;
    return nullptr;
}

void CardView::configure(CardFaceType face, CardSuitType suit) {
    _face = face;
    _suit = suit;

    _frontNode->removeAllChildren();
    const Size cardSize = CardResConfig::getCardSize();
    const cocos2d::Size cocosCardSize(cardSize.width, cardSize.height);

    auto* background = cocos2d::Sprite::create(CardResConfig::getFrontBackgroundPath());
    background->setPosition(cocos2d::Vec2(cocosCardSize.width * 0.5F, cocosCardSize.height * 0.5F));
    _frontNode->addChild(background);

    auto* smallNumber = cocos2d::Sprite::create(CardResConfig::getSmallNumberPath(face, suit));
    smallNumber->setAnchorPoint(cocos2d::Vec2::ANCHOR_TOP_LEFT);
    smallNumber->setPosition(cocos2d::Vec2(kCornerInset, cocosCardSize.height - kCornerInset));
    _frontNode->addChild(smallNumber);

    auto* suitSprite = cocos2d::Sprite::create(CardResConfig::getSuitPath(suit));
    suitSprite->setAnchorPoint(cocos2d::Vec2::ANCHOR_TOP_RIGHT);
    suitSprite->setPosition(cocos2d::Vec2(cocosCardSize.width - kCornerInset, cocosCardSize.height - kCornerInset));
    _frontNode->addChild(suitSprite);

    auto* bigNumber = cocos2d::Sprite::create(CardResConfig::getBigNumberPath(face, suit));
    bigNumber->setPosition(cocos2d::Vec2(cocosCardSize.width * 0.5F, cocosCardSize.height * 0.47F));
    _frontNode->addChild(bigNumber);
}

void CardView::applyState(const CardModel& cardModel, bool syncPosition) {
    if (syncPosition) {
        setPosition(cardModel.currentPosition.x, cardModel.currentPosition.y);
    }

    _frontNode->setVisible(cardModel.isFaceUp);
    _backNode->setVisible(!cardModel.isFaceUp);
    _highlightNode->setVisible(cardModel.isEnabled && cardModel.isFaceUp);
    setScale(cardModel.isEnabled ? 1.0F : 0.98F);
}

void CardView::setClickHandler(bool clickable, const std::function<void(int)>& onClick) {
    _clickable = clickable;
    _onClick = onClick;
}

int CardView::getCardId() const {
    return _cardId;
}

bool CardView::init(int cardId) {
    if (!Node::init()) {
        return false;
    }

    _cardId = cardId;
    const Size cardSize = CardResConfig::getCardSize();
    setContentSize(cocos2d::Size(cardSize.width, cardSize.height));
    setAnchorPoint(cocos2d::Vec2::ANCHOR_MIDDLE);
    buildNodes();

    _touchListener = cocos2d::EventListenerTouchOneByOne::create();
    _touchListener->setSwallowTouches(false);
    _touchListener->onTouchBegan = [this](cocos2d::Touch* touch, cocos2d::Event*) {
        if (!_clickable || !hitTest(touch->getLocation())) {
            return false;
        }

        setScale(0.97F);
        return true;
    };
    _touchListener->onTouchEnded = [this](cocos2d::Touch* touch, cocos2d::Event*) {
        setScale(1.0F);
        if (_clickable && _onClick && hitTest(touch->getLocation())) {
            _onClick(_cardId);
        }
    };
    _touchListener->onTouchCancelled = [this](cocos2d::Touch*, cocos2d::Event*) {
        setScale(1.0F);
    };
    _eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);
    return true;
}

bool CardView::hitTest(const cocos2d::Vec2& worldPoint) const {
    return getBoundingBox().containsPoint(getParent()->convertToNodeSpace(worldPoint));
}

void CardView::buildNodes() {
    const Size cardSize = CardResConfig::getCardSize();
    const cocos2d::Vec2 points[] = {cocos2d::Vec2(1.0F, 1.0F),
                                    cocos2d::Vec2(cardSize.width - 1.0F, 1.0F),
                                    cocos2d::Vec2(cardSize.width - 1.0F, cardSize.height - 1.0F),
                                    cocos2d::Vec2(1.0F, cardSize.height - 1.0F)};

    _frontNode = cocos2d::Node::create();
    addChild(_frontNode);

    auto* backLayer = cocos2d::LayerColor::create(cocos2d::Color4B(34, 121, 233, 255),
                                                  static_cast<int>(cardSize.width),
                                                  static_cast<int>(cardSize.height));
    auto* backBorder = cocos2d::DrawNode::create();
    backBorder->drawPolygon(points, 4, cocos2d::Color4F(0.0F, 0.0F, 0.0F, 0.0F), 3.0F, cocos2d::Color4F::WHITE);
    backLayer->addChild(backBorder);

    _backNode = cocos2d::Node::create();
    _backNode->addChild(backLayer);
    addChild(_backNode);

    _highlightNode = cocos2d::DrawNode::create();
    _highlightNode->drawPolygon(points,
                                4,
                                cocos2d::Color4F(0.0F, 0.0F, 0.0F, 0.0F),
                                6.0F,
                                cocos2d::Color4F(0.26F, 0.82F, 0.32F, 1.0F));
    _highlightNode->setVisible(false);
    addChild(_highlightNode);
}

}  // namespace cardgame
